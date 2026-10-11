package com.vitacar.companion

import android.app.Activity
import android.app.AlertDialog
import android.app.DatePickerDialog
import android.app.TimePickerDialog
import android.content.Context
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Build
import android.os.Bundle
import android.text.InputFilter
import android.text.InputType
import android.text.SpannableString
import android.text.Spanned
import android.text.style.RelativeSizeSpan
import android.view.Gravity
import android.view.View
import android.view.ViewGroup.LayoutParams.MATCH_PARENT
import android.view.ViewGroup.LayoutParams.WRAP_CONTENT
import android.view.WindowInsets
import android.widget.Button
import android.widget.EditText
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView
import android.widget.Toast
import java.time.LocalDate
import java.time.LocalTime
import java.time.format.DateTimeFormatter
import java.time.temporal.ChronoUnit

/** Calendario con notas por colores (se ven en la app Agenda de la Vita) y pronóstico del día. */
class AgendaActivity : Activity() {

    companion object {
        /** Códigos WMO de Open-Meteo, con los mismos textos que la Vita. */
        fun weatherText(code: Int) = tr(
            when {
                code == 0 -> R.string.wx_clear
                code <= 2 -> R.string.wx_partly
                code == 3 -> R.string.wx_cloudy
                code <= 48 -> R.string.wx_fog
                code <= 57 -> R.string.wx_drizzle
                code <= 67 -> R.string.wx_rain
                code <= 77 -> R.string.wx_snow
                code <= 82 -> R.string.wx_showers
                code <= 86 -> R.string.wx_snow_showers
                else -> R.string.wx_storm
            },
        )

        /** "Poco nuboso · 21° / 12°" para ese día, o null si no hay pronóstico. */
        fun forecastFor(date: LocalDate): String? {
            val days = VitaHub.lastWeather()?.optJSONArray("days") ?: return null
            for (i in 0 until days.length()) {
                val d = days.getJSONObject(i)
                if (d.optString("date") == date.toString()) {
                    return "${weatherText(d.optInt("code"))} · " +
                        "${AppSettings.temp(d.optDouble("max"))}° / ${AppSettings.temp(d.optDouble("min"))}°"
                }
            }
            return null
        }

        fun capitalize(s: String) = s.replaceFirstChar { it.uppercase(AppSettings.locale()) }

        /** Fecha con el patrón de cada idioma (date_long, date_short). */
        fun formatDate(d: LocalDate, pattern: Int): String =
            capitalize(d.format(DateTimeFormatter.ofPattern(tr(pattern), AppSettings.locale())))
    }

    private val bg = Color.rgb(12, 14, 18)
    private val card = Color.rgb(34, 38, 47)
    private val dim = Color.rgb(146, 152, 165)
    private val accent = Color.rgb(0, 190, 180)

    private var selected: LocalDate = LocalDate.now()
    private var lastColor = 0

    private lateinit var monthTitle: TextView
    private lateinit var grid: LinearLayout
    private lateinit var dayTitle: TextView
    private lateinit var weatherText: TextView
    private lateinit var notesList: LinearLayout
    private val hubListener: () -> Unit = { if (AppSettings.values.lang != shownLang) recreate() else refresh() }
    private var shownLang = ""

    override fun attachBaseContext(base: Context) {
        super.attachBaseContext(AppSettings.wrap(base))
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        shownLang = AppSettings.values.lang
        AgendaStore.init(this)
        setContentView(buildUi())
    }

    override fun onResume() {
        super.onResume()
        if (AppSettings.values.lang != shownLang) {
            recreate()
            return
        }
        VitaHub.addListener(hubListener)
        refresh()
    }

    override fun onPause() {
        VitaHub.removeListener(hubListener)
        super.onPause()
    }

    // ---------- Interfaz ----------

    private fun dp(v: Int) = (v * resources.displayMetrics.density).toInt()

    private fun text(content: String, size: Float, color: Int = Color.WHITE, bold: Boolean = false) =
        TextView(this).apply {
            text = content
            textSize = size
            setTextColor(color)
            if (bold) typeface = Typeface.DEFAULT_BOLD
        }

    private fun rounded(color: Int, radius: Int, strokeColor: Int? = null) = GradientDrawable().apply {
        setColor(color)
        cornerRadius = dp(radius).toFloat()
        if (strokeColor != null) setStroke(dp(2), strokeColor)
    }

    /** Texto oscuro sobre los colores claros (naranja, amarillo). */
    private fun textOn(color: Int): Int {
        val lum = 0.299 * Color.red(color) + 0.587 * Color.green(color) + 0.114 * Color.blue(color)
        return if (lum > 165) bg else Color.WHITE
    }

    private fun buildUi(): View {
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(16), dp(24), dp(16), dp(32))
        }
        root.addView(text(getString(R.string.header_agenda), 28f, bold = true))
        root.addView(
            text(getString(R.string.agenda_desc), 13f, dim)
                .apply { setPadding(0, 0, 0, dp(12)) },
        )

        // Cabecera del mes: ‹ Octubre 2026 › Hoy
        val head = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
        }
        head.addView(Button(this).apply {
            text = "‹"
            textSize = 20f
            setOnClickListener { selected = selected.minusMonths(1); refresh() }
        }, LinearLayout.LayoutParams(dp(52), WRAP_CONTENT))
        monthTitle = text("", 20f, bold = true).apply { gravity = Gravity.CENTER }
        head.addView(monthTitle, LinearLayout.LayoutParams(0, WRAP_CONTENT, 1f))
        head.addView(Button(this).apply {
            text = "›"
            textSize = 20f
            setOnClickListener { selected = selected.plusMonths(1); refresh() }
        }, LinearLayout.LayoutParams(dp(52), WRAP_CONTENT))
        head.addView(Button(this).apply {
            text = getString(R.string.today)
            isAllCaps = false
            setOnClickListener { selected = LocalDate.now(); refresh() }
        })
        root.addView(head)

        val dow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        resources.getStringArray(R.array.weekday_letters).forEach {
            dow.addView(
                text(it, 13f, dim).apply { gravity = Gravity.CENTER },
                LinearLayout.LayoutParams(0, WRAP_CONTENT, 1f),
            )
        }
        root.addView(dow, LinearLayout.LayoutParams(MATCH_PARENT, WRAP_CONTENT).apply { topMargin = dp(8) })

        grid = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        root.addView(grid)

        // Día elegido
        dayTitle = text("", 20f, bold = true).apply { setPadding(0, dp(20), 0, dp(6)) }
        root.addView(dayTitle)
        weatherText = text("", 15f).apply {
            setPadding(dp(16), dp(12), dp(16), dp(12))
            background = rounded(card, 14)
        }
        root.addView(weatherText, LinearLayout.LayoutParams(MATCH_PARENT, WRAP_CONTENT))

        notesList = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        root.addView(notesList)

        root.addView(Button(this).apply {
            text = getString(R.string.add_note)
            setOnClickListener { editNote(null) }
        }, LinearLayout.LayoutParams(MATCH_PARENT, WRAP_CONTENT).apply { topMargin = dp(12) })

        return ScrollView(this).apply {
            setBackgroundColor(bg)
            addView(root)
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                setOnApplyWindowInsetsListener { v, insets ->
                    val bars = insets.getInsets(WindowInsets.Type.systemBars())
                    v.setPadding(bars.left, bars.top, bars.right, bars.bottom)
                    insets
                }
            }
        }
    }

    private fun refresh() {
        monthTitle.text = capitalize(selected.format(DateTimeFormatter.ofPattern("LLLL yyyy", AppSettings.locale())))
        buildGrid()

        dayTitle.text = formatDate(selected, R.string.date_long)
        val today = LocalDate.now()
        val diff = ChronoUnit.DAYS.between(today, selected)
        val forecast = forecastFor(selected)
        weatherText.text = when {
            forecast != null -> {
                val place = VitaHub.lastWeather()?.optString("place").orEmpty()
                if (place.isNotEmpty()) "$forecast\n$place" else forecast
            }
            VitaHub.lastWeather() == null -> getString(R.string.fc_press_start)
            diff < 0 -> getString(R.string.fc_past)
            else -> getString(R.string.fc_none)
        }
        weatherText.setTextColor(if (forecast != null) Color.WHITE else dim)

        notesList.removeAllViews()
        val notes = AgendaStore.forDate(selected.toString())
        if (notes.isEmpty()) {
            notesList.addView(text(getString(R.string.no_notes_day), 14f, dim).apply { setPadding(0, dp(14), 0, 0) })
        }
        notes.forEach { notesList.addView(noteRow(it)) }
    }

    private fun buildGrid() {
        grid.removeAllViews()
        val first = selected.withDayOfMonth(1)
        val offset = first.dayOfWeek.value - 1
        val days = selected.lengthOfMonth()
        val today = LocalDate.now()
        val byDay = AgendaStore.all().filter { it.date.startsWith(first.toString().substring(0, 8)) }
            .groupBy { it.date }

        var day = 1 - offset
        while (day <= days) {
            val row = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
            for (c in 0 until 7) {
                val cell = TextView(this).apply {
                    gravity = Gravity.CENTER
                    textSize = 16f
                }
                if (day in 1..days) {
                    val date = first.withDayOfMonth(day)
                    val notes = byDay[date.toString()].orEmpty()
                    val fill = if (notes.isNotEmpty()) AgendaStore.COLORS[notes[0].color].second else bg
                    val stroke = when (date) {
                        selected -> Color.WHITE
                        today -> accent
                        else -> null
                    }
                    cell.background = rounded(fill, 10, stroke)
                    cell.setTextColor(if (notes.isNotEmpty()) textOn(fill) else Color.WHITE)
                    if (date == today) cell.typeface = Typeface.DEFAULT_BOLD
                    val label = if (notes.size > 1) "$day\n" + "•".repeat(minOf(notes.size, 4)) else "$day"
                    cell.text = SpannableString(label).apply {
                        if (notes.size > 1) {
                            setSpan(RelativeSizeSpan(0.7f), label.indexOf('\n'), label.length, Spanned.SPAN_EXCLUSIVE_EXCLUSIVE)
                        }
                    }
                    cell.setLineSpacing(0f, 0.8f)
                    cell.setOnClickListener {
                        // Segundo toque en el día elegido: añadir una nota.
                        if (selected == date) editNote(null)
                        selected = date
                        refresh()
                    }
                }
                row.addView(cell, LinearLayout.LayoutParams(0, dp(48), 1f).apply { setMargins(dp(2), dp(2), dp(2), dp(2)) })
                day++
            }
            grid.addView(row)
        }
    }

    private fun noteRow(n: AgendaStore.Note): View {
        val row = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            background = rounded(card, 14)
            setOnClickListener { editNote(n) }
        }
        row.addView(View(this).apply { background = rounded(AgendaStore.COLORS[n.color].second, 4) },
            LinearLayout.LayoutParams(dp(8), MATCH_PARENT))
        val body = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(14), dp(10), dp(14), dp(10))
        }
        val title = n.title.ifBlank { getString(R.string.note) }
        val time = AppSettings.formatTime(n.time)
        body.addView(text(if (n.time.isNotEmpty()) "$time  ·  $title" else title, 16f, bold = true))
        if (n.text.isNotBlank()) body.addView(text(n.text, 14f, dim))
        row.addView(body, LinearLayout.LayoutParams(0, WRAP_CONTENT, 1f))
        return row.apply {
            layoutParams = LinearLayout.LayoutParams(MATCH_PARENT, WRAP_CONTENT).apply { topMargin = dp(8) }
        }
    }

    // ---------- Crear y editar ----------

    private fun editNote(existing: AgendaStore.Note?) {
        var date = existing?.let { LocalDate.parse(it.date) } ?: selected
        var time = existing?.time ?: ""
        var color = existing?.color ?: lastColor

        val form = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(20), dp(8), dp(20), 0)
        }
        val titleField = EditText(this).apply {
            hint = getString(R.string.note_title_hint)
            setText(existing?.title.orEmpty())
            inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_FLAG_CAP_SENTENCES
            filters = arrayOf<InputFilter>(InputFilter.LengthFilter(80))
        }
        form.addView(titleField)
        val textField = EditText(this).apply {
            hint = getString(R.string.note_details_hint)
            setText(existing?.text.orEmpty())
            inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_FLAG_MULTI_LINE or
                InputType.TYPE_TEXT_FLAG_CAP_SENTENCES
            minLines = 2
            filters = arrayOf<InputFilter>(InputFilter.LengthFilter(200))
        }
        form.addView(textField)

        val whenRow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        val dateButton = Button(this).apply { isAllCaps = false }
        val timeButton = Button(this).apply { isAllCaps = false }
        fun updateWhen() {
            dateButton.text = formatDate(date, R.string.date_short)
            timeButton.text = if (time.isEmpty()) getString(R.string.all_day) else AppSettings.formatTime(time)
        }
        dateButton.setOnClickListener {
            DatePickerDialog(this, { _, y, m, d -> date = LocalDate.of(y, m + 1, d); updateWhen() },
                date.year, date.monthValue - 1, date.dayOfMonth).show()
        }
        timeButton.setOnClickListener {
            val (h, m) = time.split(":").takeIf { it.size == 2 }?.map { it.toInt() } ?: listOf(9, 0)
            TimePickerDialog(
                this, { _, hh, mm -> time = LocalTime.of(hh, mm).toString(); updateWhen() }, h, m,
                !AppSettings.values.clock12,
            ).apply { setButton(AlertDialog.BUTTON_NEUTRAL, getString(R.string.all_day)) { _, _ -> time = ""; updateWhen() } }
                .show()
        }
        updateWhen()
        whenRow.addView(dateButton, LinearLayout.LayoutParams(0, WRAP_CONTENT, 1f))
        whenRow.addView(timeButton, LinearLayout.LayoutParams(0, WRAP_CONTENT, 1f))
        form.addView(whenRow)

        form.addView(text(getString(R.string.color), 13f, dim).apply { setPadding(0, dp(10), 0, dp(6)) })
        val colors = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        val colorNames = resources.getStringArray(R.array.note_colors)
        val swatches = AgendaStore.COLORS.mapIndexed { i, (_, c) ->
            View(this).apply {
                contentDescription = colorNames.getOrNull(i)
                setOnClickListener {
                    color = i
                    for (j in 0 until colors.childCount) {
                        colors.getChildAt(j).background = swatch(AgendaStore.COLORS[j].second, j == color)
                    }
                }
                background = swatch(c, i == color)
            }
        }
        swatches.forEach {
            colors.addView(it, LinearLayout.LayoutParams(0, dp(34), 1f).apply { setMargins(dp(3), 0, dp(3), 0) })
        }
        form.addView(colors)

        val builder = AlertDialog.Builder(this, android.R.style.Theme_DeviceDefault_Dialog_Alert)
            .setTitle(if (existing == null) R.string.new_note else R.string.edit_note)
            .setView(ScrollView(this).apply { addView(form) })
            .setPositiveButton(R.string.save) { _, _ ->
                val title = titleField.text.toString().trim()
                val body = textField.text.toString().trim()
                if (title.isEmpty() && body.isEmpty()) {
                    Toast.makeText(this, R.string.empty_note, Toast.LENGTH_SHORT).show()
                    return@setPositiveButton
                }
                lastColor = color
                AgendaStore.put(
                    AgendaStore.Note(existing?.id ?: AgendaStore.newId(), date.toString(), time, title, body, color),
                )
                selected = date
                refresh()
            }
            .setNegativeButton(R.string.cancel, null)
        if (existing != null) {
            builder.setNeutralButton(R.string.delete) { _, _ ->
                AlertDialog.Builder(this, android.R.style.Theme_DeviceDefault_Dialog_Alert)
                    .setMessage(getString(R.string.delete_confirm, existing.title.ifBlank { getString(R.string.note) }))
                    .setPositiveButton(R.string.delete) { _, _ -> AgendaStore.delete(existing.id); refresh() }
                    .setNegativeButton(R.string.cancel, null)
                    .show()
            }
        }
        builder.show()
    }

    private fun swatch(c: Int, chosen: Boolean) = GradientDrawable().apply {
        setColor(c)
        cornerRadius = dp(17).toFloat()
        if (chosen) setStroke(dp(3), Color.WHITE)
    }
}
