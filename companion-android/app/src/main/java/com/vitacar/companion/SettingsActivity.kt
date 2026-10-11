package com.vitacar.companion

import android.app.Activity
import android.content.Context
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Build
import android.os.Bundle
import android.view.View
import android.view.ViewGroup.LayoutParams.MATCH_PARENT
import android.view.ViewGroup.LayoutParams.WRAP_CONTENT
import android.view.WindowInsets
import android.widget.LinearLayout
import android.widget.RadioButton
import android.widget.RadioGroup
import android.widget.ScrollView
import android.widget.TextView

/** Idioma, unidades, temperatura y reloj. Se comparten con la Vita. */
class SettingsActivity : Activity() {

    private val bg = Color.rgb(12, 14, 18)
    private val card = Color.rgb(34, 38, 47)
    private val dim = Color.rgb(146, 152, 165)

    private var shownLang = ""
    private val hubListener: () -> Unit = { if (AppSettings.values.lang != shownLang) recreate() else rebuild() }

    override fun attachBaseContext(base: Context) {
        super.attachBaseContext(AppSettings.wrap(base))
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        shownLang = AppSettings.values.lang
        rebuild()
    }

    override fun onResume() {
        super.onResume()
        VitaHub.addListener(hubListener)
    }

    override fun onPause() {
        VitaHub.removeListener(hubListener)
        super.onPause()
    }

    private fun dp(v: Int) = (v * resources.displayMetrics.density).toInt()

    private fun text(content: String, size: Float, color: Int = Color.WHITE, bold: Boolean = false) =
        TextView(this).apply {
            text = content
            textSize = size
            setTextColor(color)
            if (bold) typeface = Typeface.DEFAULT_BOLD
        }

    /** Tarjeta con un título y una opción por línea; al elegir una se llama a onPick con su índice. */
    private fun choice(title: String, options: List<String>, chosen: Int, onPick: (Int) -> Unit): View {
        val box = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(16), dp(12), dp(16), dp(8))
            background = GradientDrawable().apply {
                setColor(card)
                cornerRadius = dp(16).toFloat()
            }
            layoutParams = LinearLayout.LayoutParams(MATCH_PARENT, WRAP_CONTENT).apply { topMargin = dp(12) }
        }
        box.addView(text(title, 13f, dim))
        val group = RadioGroup(this)
        options.forEachIndexed { i, label ->
            group.addView(RadioButton(this).apply {
                id = View.generateViewId()
                text = label
                textSize = 16f
                setTextColor(Color.WHITE)
                isChecked = i == chosen
                setOnClickListener { if (i != chosen) onPick(i) }
            })
        }
        box.addView(group)
        return box
    }

    private fun rebuild() {
        val v = AppSettings.values
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(20), dp(28), dp(20), dp(32))
        }
        root.addView(text(getString(R.string.settings), 28f, bold = true))
        root.addView(text(getString(R.string.set_sync_note), 13f, dim).apply { setPadding(0, dp(4), 0, dp(4)) })

        root.addView(choice(getString(R.string.set_language), AppSettings.LANG_NAMES, AppSettings.LANGS.indexOf(v.lang)) {
            AppSettings.set(v.copy(lang = AppSettings.LANGS[it]))
        })
        root.addView(choice(
            getString(R.string.set_units), listOf(getString(R.string.set_metric), getString(R.string.set_imperial)),
            if (v.imperial) 1 else 0,
        ) { AppSettings.set(v.copy(imperial = it == 1)) })
        root.addView(choice(
            getString(R.string.set_temp), listOf("Celsius (°C)", "Fahrenheit (°F)"), if (v.fahrenheit) 1 else 0,
        ) { AppSettings.set(v.copy(fahrenheit = it == 1)) })
        root.addView(choice(
            getString(R.string.set_clock), listOf(getString(R.string.set_24h), getString(R.string.set_12h)),
            if (v.clock12) 1 else 0,
        ) { AppSettings.set(v.copy(clock12 = it == 1)) })

        @Suppress("DEPRECATION")
        val version = packageManager.getPackageInfo(packageName, 0).versionName.orEmpty()
        root.addView(text(getString(R.string.set_version, version), 13f, dim).apply { setPadding(0, dp(20), 0, 0) })

        setContentView(ScrollView(this).apply {
            setBackgroundColor(bg)
            addView(root)
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                setOnApplyWindowInsetsListener { view, insets ->
                    val bars = insets.getInsets(WindowInsets.Type.systemBars())
                    view.setPadding(bars.left, bars.top, bars.right, bars.bottom)
                    insets
                }
            }
        })
    }
}
