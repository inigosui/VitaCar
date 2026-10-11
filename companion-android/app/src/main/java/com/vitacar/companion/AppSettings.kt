package com.vitacar.companion

import android.content.Context
import android.content.res.Configuration
import android.text.format.DateFormat
import org.json.JSONObject
import java.time.LocalTime
import java.time.format.DateTimeFormatter
import java.util.Locale
import kotlin.math.roundToInt
import kotlin.math.roundToLong

/**
 * Ajustes del usuario: idioma, unidades, temperatura y reloj. Se comparten con la Vita
 * (mensaje "settings"): al conectar gana el cambio más reciente y, si empatan, el del móvil.
 */
object AppSettings {

    data class Values(
        val lang: String,
        val imperial: Boolean,
        val fahrenheit: Boolean,
        val clock12: Boolean,
        val ts: Long,           // segundos desde 1970 del último cambio; 0 = valores por defecto
    )

    val LANGS = listOf("es", "en", "fr", "de", "it")
    val LANG_NAMES = listOf("Español", "English", "Français", "Deutsch", "Italiano")

    private const val PREFS = "settings"
    private const val M_PER_MILE = 1609.344

    private lateinit var app: Context
    @Volatile
    private var current: Values? = null
    private var localized: Context? = null
    private var localizedLang = ""

    fun init(ctx: Context) {
        if (current != null) return
        app = ctx.applicationContext
        current = load()
    }

    val values: Values get() = current!!

    fun locale(): Locale = Locale.forLanguageTag(values.lang)

    /** Para attachBaseContext de actividades y servicios. */
    fun wrap(base: Context): Context {
        init(base)
        val config = Configuration(base.resources.configuration).apply { setLocale(locale()) }
        return base.createConfigurationContext(config)
    }

    /** Contexto con el idioma elegido, para textos fuera de las actividades. */
    @Synchronized
    fun res(): Context {
        val lang = values.lang
        if (localized == null || localizedLang != lang) {
            localized = wrap(app)
            localizedLang = lang
        }
        return localized!!
    }

    // ---------- Guardar y sincronizar ----------

    private fun load(): Values {
        val p = app.getSharedPreferences(PREFS, Context.MODE_PRIVATE)
        if (p.contains("lang")) {
            return Values(
                p.getString("lang", "en")!!, p.getBoolean("imperial", false), p.getBoolean("fahrenheit", false),
                p.getBoolean("clock12", false), p.getLong("ts", 0),
            )
        }
        // Primera vez: lo que tenga puesto el móvil.
        val sys = Locale.getDefault()
        val us = sys.country == "US"
        return Values(
            if (sys.language in LANGS) sys.language else "en", us, us, !DateFormat.is24HourFormat(app), 0,
        )
    }

    private fun save(v: Values) {
        app.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit()
            .putString("lang", v.lang).putBoolean("imperial", v.imperial).putBoolean("fahrenheit", v.fahrenheit)
            .putBoolean("clock12", v.clock12).putLong("ts", v.ts).apply()
    }

    /** Cambio hecho en el móvil: se guarda y se manda a la Vita. */
    fun set(v: Values) {
        val nv = v.copy(ts = System.currentTimeMillis() / 1000)
        current = nv
        save(nv)
        VitaHub.connection?.sendJson(toMsg())
        VitaHub.notifyListeners()
    }

    fun toMsg(): JSONObject = values.let {
        VitaHub.msg(
            "settings",
            "lang" to it.lang,
            "units" to if (it.imperial) "imperial" else "metric",
            "temp" to if (it.fahrenheit) "f" else "c",
            "clock" to if (it.clock12) 12 else 24,
            "ts" to it.ts,
        )
    }

    /** Ajustes que manda la Vita al conectar o al cambiarlos allí. */
    fun onVitaSettings(msg: JSONObject) {
        val lang = msg.optString("lang").take(2)
        if (lang !in LANGS) return
        val remote = Values(
            lang, msg.optString("units") == "imperial", msg.optString("temp") == "f", msg.optInt("clock") == 12,
            msg.optLong("ts"),
        )
        val mine = values
        when {
            remote.ts > mine.ts -> {
                current = remote
                save(remote)
                VitaHub.notifyListeners()
            }
            remote.ts < mine.ts -> VitaHub.connection?.sendJson(toMsg())
        }
    }

    // ---------- Formatos ----------

    fun formatDistance(m: Double): String {
        val loc = locale()
        if (values.imperial) {
            val mi = m / M_PER_MILE
            return when {
                mi < 0.1 -> "${(m * 3.28084 / 50).roundToLong() * 50} ft"
                mi < 100 -> String.format(loc, "%.1f mi", mi)
                else -> "${mi.roundToLong()} mi"
            }
        }
        return when {
            m < 1000 -> "${(m / 10).roundToLong() * 10} m"
            m < 100_000 -> String.format(loc, "%.1f km", m / 1000)
            else -> "${(m / 1000).roundToLong()} km"
        }
    }

    fun formatDuration(s: Double): String {
        val min = maxOf(1L, (s / 60).roundToLong())
        return if (min < 60) "$min min" else String.format(Locale.US, "%d h %02d min", min / 60, min % 60)
    }

    fun temp(celsius: Double): Int = (if (values.fahrenheit) celsius * 9 / 5 + 32 else celsius).roundToInt()

    /** "14:05" (como se guarda y se envía) en el formato elegido. */
    fun formatTime(hhmm: String): String = try {
        formatTime(LocalTime.parse(hhmm))
    } catch (_: Exception) {
        hhmm
    }

    fun formatTime(t: LocalTime): String =
        t.format(DateTimeFormatter.ofPattern(if (values.clock12) "h:mm a" else "H:mm", Locale.US))
}

/** Texto en el idioma elegido, desde cualquier sitio. */
fun tr(id: Int, vararg args: Any): String = AppSettings.res().getString(id, *args)
