#!/usr/bin/env python3
"""Genera los strings.xml de la app Android (inglés por defecto, es, fr, de, it) desde una sola tabla.

Uso: python3 tools/gen_strings.py companion-android/app/src/main/res
"""
import os
import sys

LANGS = ["es", "en", "fr", "de", "it"]
FOLDER = {"en": "values", "es": "values-es", "fr": "values-fr", "de": "values-de", "it": "values-it"}

S = {}
A = {}


def s(key, es, en, fr, de, it):
    S[key] = dict(zip(LANGS, [es, en, fr, de, it]))


def a(key, es, en, fr, de, it):
    A[key] = dict(zip(LANGS, [es, en, fr, de, it]))


# ---------- Pantalla principal ----------
s("app_tagline", "Tu PS Vita como pantalla del coche", "Your PS Vita as a car display",
  "Votre PS Vita comme écran de voiture", "Deine PS Vita als Autodisplay", "La tua PS Vita come schermo dell'auto")
s("settings", "Ajustes", "Settings", "Réglages", "Einstellungen", "Impostazioni")
s("audio_perm_denied", "Sin ese permiso el sonido sigue saliendo por el móvil.",
  "Without that permission, sound keeps playing on the phone.",
  "Sans cette autorisation, le son reste sur le téléphone.",
  "Ohne diese Berechtigung bleibt der Ton auf dem Handy.",
  "Senza questo permesso l'audio resta sul telefono.")
s("share_searching", "Buscando el sitio compartido…", "Looking up the shared place…", "Recherche du lieu partagé…",
  "Geteilter Ort wird gesucht…", "Cerco il luogo condiviso…")
s("share_not_found", "No se ha encontrado ese sitio. Búscalo en «Ruta».",
  "Couldn't find that place. Search for it under “Route”.",
  "Lieu introuvable. Cherchez-le dans « Itinéraire ».",
  "Ort nicht gefunden. Suche ihn unter „Route“.",
  "Luogo non trovato. Cercalo in «Percorso».")
s("destination_toast", "Destino: %1$s", "Destination: %1$s", "Destination : %1$s", "Ziel: %1$s", "Destinazione: %1$s")
s("searching", "Buscando…", "Searching…", "Recherche…", "Suche…", "Ricerca…")
s("no_results", "Sin resultados.", "No results.", "Aucun résultat.", "Keine Ergebnisse.", "Nessun risultato.")

s("perm_notif_title", "Notificación del servicio", "Service notification", "Notification du service",
  "Dienst-Benachrichtigung", "Notifica del servizio")
s("perm_notif_desc", "Para mostrar «VitaCar conectado» mientras funciona.",
  "To show “VitaCar connected” while it runs.",
  "Pour afficher « VitaCar connecté » pendant son fonctionnement.",
  "Um „VitaCar verbunden“ anzuzeigen, solange es läuft.",
  "Per mostrare «VitaCar connesso» mentre è in funzione.")
s("perm_location_title", "Ubicación", "Location", "Position", "Standort", "Posizione")
s("perm_location_desc", "Tu posición y velocidad en el mapa de la Vita, y el tiempo de tu zona.",
  "Your position and speed on the Vita's map, and the weather where you are.",
  "Votre position et votre vitesse sur la carte de la Vita, et la météo locale.",
  "Deine Position und Geschwindigkeit auf der Karte der Vita und das Wetter vor Ort.",
  "La tua posizione e velocità sulla mappa della Vita e il meteo della tua zona.")
s("perm_calls_title", "Llamadas y contactos", "Calls and contacts", "Appels et contacts", "Anrufe und Kontakte",
  "Chiamate e contatti")
s("perm_calls_desc", "Ver quién llama, contestar y colgar desde la Vita.",
  "See who's calling, answer and hang up from the Vita.",
  "Voir qui appelle, répondre et raccrocher depuis la Vita.",
  "Sehen, wer anruft, und von der Vita aus annehmen und auflegen.",
  "Vedere chi chiama, rispondere e riagganciare dalla Vita.")
s("perm_notif_access_title", "Acceso a notificaciones", "Notification access", "Accès aux notifications",
  "Zugriff auf Benachrichtigungen", "Accesso alle notifiche")
s("perm_notif_access_desc",
  "Mensajes, música de cualquier app e indicaciones de Google Maps o Waze. Si Android dice «Ajuste restringido»: "
  "Ajustes › Aplicaciones › VitaCar › ⋮ › «Permitir ajustes restringidos», y vuelve a intentarlo.",
  "Messages, music from any app and Google Maps or Waze directions. If Android says “Restricted setting”: "
  "Settings › Apps › VitaCar › ⋮ › “Allow restricted settings”, then try again.",
  "Messages, musique de n'importe quelle app et indications de Google Maps ou Waze. Si Android affiche "
  "« Paramètre restreint » : Paramètres › Applications › VitaCar › ⋮ › « Autoriser les paramètres restreints », "
  "puis réessayez.",
  "Nachrichten, Musik aus jeder App und Anweisungen von Google Maps oder Waze. Wenn Android „Eingeschränkte "
  "Einstellung“ meldet: Einstellungen › Apps › VitaCar › ⋮ › „Eingeschränkte Einstellungen zulassen“ und erneut "
  "versuchen.",
  "Messaggi, musica da qualsiasi app e indicazioni di Google Maps o Waze. Se Android dice «Impostazione con "
  "limitazioni»: Impostazioni › App › VitaCar › ⋮ › «Consenti impostazioni con limitazioni», poi riprova.")
s("perm_battery_title", "Batería sin restricciones", "Unrestricted battery", "Batterie sans restriction",
  "Akku ohne Einschränkungen", "Batteria senza restrizioni")
s("perm_battery_desc", "Para que Android no cierre la conexión con la pantalla apagada.",
  "So Android doesn't close the connection when the screen is off.",
  "Pour qu'Android ne coupe pas la connexion écran éteint.",
  "Damit Android die Verbindung bei ausgeschaltetem Bildschirm nicht beendet.",
  "Perché Android non chiuda la connessione a schermo spento.")
s("grant", "Conceder", "Grant", "Autoriser", "Erlauben", "Consenti")

s("header_agenda", "Agenda", "Calendar", "Agenda", "Kalender", "Agenda")
s("open_agenda", "Abrir agenda", "Open calendar", "Ouvrir l'agenda", "Kalender öffnen", "Apri agenda")
s("agenda_card_desc",
  "Apunta citas y notas por colores. En la app Agenda de la Vita salen los días marcados con su color, el reloj "
  "y el tiempo previsto para el día que elijas.",
  "Jot down appointments and colour-coded notes. The Vita's Calendar app shows the marked days in their colour, "
  "the clock and the forecast for the day you pick.",
  "Notez vos rendez-vous et des notes en couleurs. L'app Agenda de la Vita affiche les jours marqués avec leur "
  "couleur, l'heure et la météo prévue pour le jour choisi.",
  "Trag Termine und farbige Notizen ein. Die Kalender-App der Vita zeigt die markierten Tage in ihrer Farbe, die "
  "Uhr und die Vorhersage für den gewählten Tag.",
  "Annota appuntamenti e note a colori. L'app Agenda della Vita mostra i giorni segnati con il loro colore, "
  "l'orologio e le previsioni per il giorno scelto.")
s("header_route", "Ruta", "Route", "Itinéraire", "Route", "Percorso")
s("clear_route", "Quitar ruta", "Clear route", "Effacer l'itinéraire", "Route löschen", "Rimuovi percorso")
s("search_hint", "Destino: dirección o sitio", "Destination: address or place", "Destination : adresse ou lieu",
  "Ziel: Adresse oder Ort", "Destinazione: indirizzo o luogo")
s("search", "Buscar", "Search", "Chercher", "Suchen", "Cerca")
s("route_card_desc",
  "También puedes elegir un sitio en Google Maps y pulsar Compartir › VitaCar. La ruta se calcula con "
  "OpenStreetMap (OSRM) y se recalcula si te desvías. Si a la vez navegas con Google Maps, sus indicaciones "
  "pueden seguir otro camino.",
  "You can also pick a place in Google Maps and tap Share › VitaCar. The route is calculated with OpenStreetMap "
  "(OSRM) and recalculated if you go off it. If you're also navigating with Google Maps, its directions may take "
  "a different way.",
  "Vous pouvez aussi choisir un lieu dans Google Maps et appuyer sur Partager › VitaCar. L'itinéraire est calculé "
  "avec OpenStreetMap (OSRM) et recalculé si vous vous en écartez. Si vous naviguez en même temps avec Google "
  "Maps, ses indications peuvent suivre un autre chemin.",
  "Du kannst auch in Google Maps einen Ort wählen und auf Teilen › VitaCar tippen. Die Route wird mit "
  "OpenStreetMap (OSRM) berechnet und neu berechnet, wenn du abweichst. Wenn du gleichzeitig mit Google Maps "
  "navigierst, können dessen Anweisungen einen anderen Weg nehmen.",
  "Puoi anche scegliere un luogo in Google Maps e toccare Condividi › VitaCar. Il percorso è calcolato con "
  "OpenStreetMap (OSRM) e ricalcolato se esci di strada. Se navighi anche con Google Maps, le sue indicazioni "
  "potrebbero seguire un'altra strada.")
s("header_sound", "Sonido por la Vita (experimental)", "Sound on the Vita (experimental)",
  "Son sur la Vita (expérimental)", "Ton über die Vita (experimentell)", "Audio dalla Vita (sperimentale)")
s("sound_card_desc",
  "Envía a la Vita el sonido de las apps, para oírlo por su altavoz, por auriculares o por un transmisor "
  "Bluetooth. Límites de Android:\n"
  "• Spotify y otras apps no dejan capturar su sonido.\n"
  "• No se capturan las llamadas ni la voz de Google Maps.\n"
  "• Android pide permiso para «emitir pantalla» cada vez que pulsas Iniciar (solo se usa el sonido, no la imagen).\n"
  "• Hay un pequeño retraso y gasta más batería. Baja el volumen del móvil si suena por los dos.",
  "Sends the apps' sound to the Vita, to hear it on its speaker, headphones or a Bluetooth transmitter. "
  "Android limits:\n"
  "• Spotify and some other apps don't allow capturing their sound.\n"
  "• Calls and the Google Maps voice aren't captured.\n"
  "• Android asks for permission to “cast your screen” every time you tap Start (only the sound is used, not the "
  "picture).\n"
  "• There's a small delay and it uses more battery. Lower the phone's volume if it plays on both.",
  "Envoie le son des apps à la Vita, pour l'écouter sur son haut-parleur, au casque ou via un émetteur Bluetooth. "
  "Limites d'Android :\n"
  "• Spotify et d'autres apps empêchent la capture de leur son.\n"
  "• Les appels et la voix de Google Maps ne sont pas capturés.\n"
  "• Android demande l'autorisation de « caster l'écran » à chaque appui sur Démarrer (seul le son est utilisé, "
  "pas l'image).\n"
  "• Il y a un léger décalage et la batterie s'use plus vite. Baissez le volume du téléphone si le son sort des deux.",
  "Schickt den Ton der Apps an die Vita, über ihren Lautsprecher, Kopfhörer oder einen Bluetooth-Sender. "
  "Grenzen von Android:\n"
  "• Spotify und andere Apps erlauben keine Aufnahme ihres Tons.\n"
  "• Anrufe und die Sprachansagen von Google Maps werden nicht übertragen.\n"
  "• Android fragt bei jedem Tippen auf Starten nach der Erlaubnis zum „Bildschirm übertragen“ (nur der Ton wird "
  "genutzt, nicht das Bild).\n"
  "• Es gibt eine kleine Verzögerung und der Akku wird stärker belastet. Senke die Lautstärke des Handys, wenn es "
  "auf beiden spielt.",
  "Invia alla Vita l'audio delle app, per sentirlo dal suo altoparlante, in cuffia o tramite un trasmettitore "
  "Bluetooth. Limiti di Android:\n"
  "• Spotify e altre app non permettono di catturarne l'audio.\n"
  "• Le chiamate e la voce di Google Maps non vengono catturate.\n"
  "• Android chiede il permesso di «trasmettere lo schermo» ogni volta che tocchi Avvia (si usa solo l'audio, non "
  "l'immagine).\n"
  "• C'è un piccolo ritardo e consuma più batteria. Abbassa il volume del telefono se suona da entrambi.")
s("sound_needs_q", "Necesita Android 10 o superior.", "Requires Android 10 or later.", "Nécessite Android 10 ou plus.",
  "Benötigt Android 10 oder neuer.", "Richiede Android 10 o successivo.")
s("header_permissions", "Permisos", "Permissions", "Autorisations", "Berechtigungen", "Permessi")
s("oem_desc",
  "Estas marcas cierran apps en segundo plano. En Información de la app › Uso de batería: activa «Permitir "
  "actividad en segundo plano» e «Inicio automático».",
  "These brands close background apps. In App info › Battery usage, turn on “Allow background activity” and "
  "“Auto launch”.",
  "Ces marques ferment les apps en arrière-plan. Dans Infos sur l'appli › Utilisation de la batterie, activez "
  "« Autoriser l'activité en arrière-plan » et « Démarrage automatique ».",
  "Diese Marken beenden Apps im Hintergrund. Unter App-Info › Akkunutzung „Hintergrundaktivität erlauben“ und "
  "„Autostart“ aktivieren.",
  "Queste marche chiudono le app in background. In Info app › Utilizzo batteria attiva «Consenti attività in "
  "background» e «Avvio automatico».")
s("open_app_info", "Abrir información de la app", "Open app info", "Ouvrir les infos de l'appli", "App-Info öffnen",
  "Apri info app")
s("header_connect", "Cómo conectar la Vita", "How to connect the Vita", "Connecter la Vita", "Vita verbinden",
  "Come collegare la Vita")
s("connect_step1",
  "1. Conecta este móvil y la Vita a la misma WiFi de 2,4 GHz (la Vita no ve la de 5 GHz): la de casa, la de "
  "otro móvil o el punto de acceso de este (sin apagado automático).",
  "1. Connect this phone and the Vita to the same 2.4 GHz WiFi (the Vita can't see 5 GHz): your home one, "
  "another phone's, or this phone's hotspot (with auto-off disabled).",
  "1. Connectez ce téléphone et la Vita au même WiFi 2,4 GHz (la Vita ne voit pas le 5 GHz) : celui de la "
  "maison, d'un autre téléphone ou le partage de connexion de celui-ci (sans arrêt automatique).",
  "1. Verbinde dieses Handy und die Vita mit demselben 2,4-GHz-WLAN (5 GHz sieht die Vita nicht): das von zu "
  "Hause, das eines anderen Handys oder den Hotspot dieses Handys (ohne automatisches Ausschalten).",
  "1. Collega questo telefono e la Vita alla stessa WiFi a 2,4 GHz (la Vita non vede quella a 5 GHz): quella di "
  "casa, quella di un altro telefono o l'hotspot di questo (senza spegnimento automatico).")
s("connect_step2", "2. En la Vita: Ajustes › Red › Configuración de Wi-Fi, y conéctate a esa red.",
  "2. On the Vita: Settings › Network › Wi-Fi Settings, and join that network.",
  "2. Sur la Vita : Paramètres › Réseau › Paramètres Wi-Fi, et connectez-vous à ce réseau.",
  "2. Auf der Vita: Einstellungen › Netzwerk › WLAN-Einstellungen, und mit diesem Netz verbinden.",
  "2. Sulla Vita: Impostazioni › Rete › Impostazioni Wi-Fi, e connettiti a quella rete.")
s("connect_step3", "3. Aquí, pulsa «Iniciar».", "3. Here, tap “Start”.", "3. Ici, appuyez sur « Démarrer ».",
  "3. Tippe hier auf „Starten“.", "3. Qui, tocca «Avvia».")
s("connect_step4", "4. Abre VitaCar en la Vita: se conectará sola (el punto «Móvil» se pone verde).",
  "4. Open VitaCar on the Vita: it connects by itself (the “Phone” dot turns green).",
  "4. Ouvrez VitaCar sur la Vita : la connexion est automatique (le point « Mobile » devient vert).",
  "4. Öffne VitaCar auf der Vita: Es verbindet sich von selbst (der Punkt „Handy“ wird grün).",
  "4. Apri VitaCar sulla Vita: si collegherà da sola (il punto «Telefono» diventa verde).")
s("header_map", "Mapa", "Map", "Carte", "Karte", "Mappa")
s("map_desc",
  "Servidor de teselas. Por defecto, OpenStreetMap (gratis, sin clave). Puedes poner otro, p. ej. MapTiler con "
  "tu clave. Usa {z}, {x} e {y}.",
  "Tile server. OpenStreetMap by default (free, no key). You can use another one, e.g. MapTiler with your key. "
  "Use {z}, {x} and {y}.",
  "Serveur de tuiles. OpenStreetMap par défaut (gratuit, sans clé). Vous pouvez en mettre un autre, p. ex. "
  "MapTiler avec votre clé. Utilisez {z}, {x} et {y}.",
  "Kachelserver. Standardmäßig OpenStreetMap (kostenlos, ohne Schlüssel). Du kannst einen anderen eintragen, "
  "z. B. MapTiler mit deinem Schlüssel. Verwende {z}, {x} und {y}.",
  "Server delle tessere. Per impostazione predefinita OpenStreetMap (gratis, senza chiave). Puoi usarne un altro, "
  "ad es. MapTiler con la tua chiave. Usa {z}, {x} e {y}.")
s("save", "Guardar", "Save", "Enregistrer", "Speichern", "Salva")
s("saved", "Guardado", "Saved", "Enregistré", "Gespeichert", "Salvato")

s("service_active", "● Servicio activo", "● Service running", "● Service actif", "● Dienst aktiv", "● Servizio attivo")
s("service_stopped", "● Servicio detenido", "● Service stopped", "● Service arrêté", "● Dienst gestoppt",
  "● Servizio fermo")
s("vita_connected", "Vita conectada (%1$s)", "Vita connected (%1$s)", "Vita connectée (%1$s)",
  "Vita verbunden (%1$s)", "Vita connessa (%1$s)")
s("vita_waiting_queries", "Esperando a la Vita… (te ha buscado %1$d veces)",
  "Waiting for the Vita… (it has looked for you %1$d times)",
  "En attente de la Vita… (elle vous a cherché %1$d fois)",
  "Warte auf die Vita… (sie hat %1$d-mal gesucht)",
  "In attesa della Vita… (ti ha cercato %1$d volte)")
s("vita_waiting", "Esperando a la Vita…", "Waiting for the Vita…", "En attente de la Vita…", "Warte auf die Vita…",
  "In attesa della Vita…")
s("vita_press_start", "Pulsa «Iniciar» para que la Vita pueda conectarse", "Tap “Start” so the Vita can connect",
  "Appuyez sur « Démarrer » pour que la Vita puisse se connecter",
  "Tippe auf „Starten“, damit sich die Vita verbinden kann",
  "Tocca «Avvia» perché la Vita possa collegarsi")
s("no_network", "Sin red. Conéctate a una WiFi o activa el punto de acceso.",
  "No network. Join a WiFi or turn on the hotspot.",
  "Pas de réseau. Connectez-vous à un WiFi ou activez le partage de connexion.",
  "Kein Netzwerk. Verbinde dich mit einem WLAN oder schalte den Hotspot ein.",
  "Nessuna rete. Connettiti a una WiFi o attiva l'hotspot.")
s("phone_addresses", "Direcciones de este móvil: %1$s", "This phone's addresses: %1$s",
  "Adresses de ce téléphone : %1$s", "Adressen dieses Handys: %1$s", "Indirizzi di questo telefono: %1$s")
s("stop", "Detener", "Stop", "Arrêter", "Stoppen", "Ferma")
s("start", "Iniciar", "Start", "Démarrer", "Starten", "Avvia")
s("today_line", "Hoy: %1$s", "Today: %1$s", "Aujourd'hui : %1$s", "Heute: %1$s", "Oggi: %1$s")
s("no_notes_lower", "sin notas", "no notes", "aucune note", "keine Notizen", "nessuna nota")
s("one_note", "1 nota (%1$s)", "1 note (%1$s)", "1 note (%1$s)", "1 Notiz (%1$s)", "1 nota (%1$s)")
s("n_notes", "%1$d notas", "%1$d notes", "%1$d notes", "%1$d Notizen", "%1$d note")
s("note", "Nota", "Note", "Note", "Notiz", "Nota")
s("route_towards", "Hacia %1$s", "To %1$s", "Vers %1$s", "Nach %1$s", "Verso %1$s")
s("route_none", "Sin destino", "No destination", "Aucune destination", "Kein Ziel", "Nessuna destinazione")
s("audio_on", "● Activado: el sonido de las apps va a la Vita", "● On: the apps' sound goes to the Vita",
  "● Activé : le son des apps va vers la Vita", "● An: Der Ton der Apps geht an die Vita",
  "● Attivo: l'audio delle app va alla Vita")
s("audio_no_perm", "● Activado, pero sin permiso: pulsa «Volver a activar»",
  "● On, but without permission: tap “Turn on again”",
  "● Activé, mais sans autorisation : appuyez sur « Réactiver »",
  "● An, aber ohne Erlaubnis: tippe auf „Erneut aktivieren“",
  "● Attivo, ma senza permesso: tocca «Riattiva»")
s("audio_will_ask", "● Activado: se pedirá permiso al pulsar «Iniciar»",
  "● On: permission will be asked when you tap “Start”",
  "● Activé : l'autorisation sera demandée en appuyant sur « Démarrer »",
  "● An: Die Erlaubnis wird beim Tippen auf „Starten“ abgefragt",
  "● Attivo: il permesso verrà chiesto toccando «Avvia»")
s("audio_off", "● Desactivado: el sonido sale por el móvil", "● Off: sound plays on the phone",
  "● Désactivé : le son sort du téléphone", "● Aus: Der Ton kommt aus dem Handy",
  "● Disattivato: l'audio esce dal telefono")
s("audio_disable", "Desactivar", "Turn off", "Désactiver", "Deaktivieren", "Disattiva")
s("audio_reenable", "Volver a activar", "Turn on again", "Réactiver", "Erneut aktivieren", "Riattiva")
s("audio_enable", "Activar", "Turn on", "Activer", "Aktivieren", "Attiva")
s("mode_car", "Coche", "Car", "Voiture", "Auto", "Auto")
s("mode_foot", "A pie", "On foot", "À pied", "Zu Fuß", "A piedi")

# ---------- Ruta ----------
s("route_waiting_location", "Esperando tu ubicación para calcular la ruta…",
  "Waiting for your location to calculate the route…",
  "En attente de votre position pour calculer l'itinéraire…",
  "Warte auf deinen Standort, um die Route zu berechnen…",
  "In attesa della tua posizione per calcolare il percorso…")
s("route_calculating", "Calculando la ruta…", "Calculating the route…", "Calcul de l'itinéraire…",
  "Route wird berechnet…", "Calcolo del percorso…")
s("route_arrived", "Has llegado a tu destino.", "You have arrived.", "Vous êtes arrivé.",
  "Du hast dein Ziel erreicht.", "Sei arrivato a destinazione.")
s("route_off", "Te has desviado: recalculando…", "Off route: recalculating…", "Vous avez dévié : nouveau calcul…",
  "Von der Route abgewichen: Neuberechnung…", "Fuori percorso: ricalcolo…")
s("route_failed", "No se pudo calcular la ruta (¿sin datos?). Se reintentará en 30 s.",
  "Couldn't calculate the route (no data?). Retrying in 30 s.",
  "Impossible de calculer l'itinéraire (pas de données ?). Nouvel essai dans 30 s.",
  "Route konnte nicht berechnet werden (keine Daten?). Neuer Versuch in 30 s.",
  "Impossibile calcolare il percorso (niente dati?). Nuovo tentativo tra 30 s.")
s("route_summary", "Ruta: %1$s · %2$s", "Route: %1$s · %2$s", "Itinéraire : %1$s · %2$s", "Route: %1$s · %2$s",
  "Percorso: %1$s · %2$s")
s("route_left", "Quedan %1$s · %2$s", "%1$s · %2$s left", "Encore %1$s · %2$s", "Noch %1$s · %2$s",
  "Mancano %1$s · %2$s")
s("destination_default", "Destino", "Destination", "Destination", "Ziel", "Destinazione")

# ---------- Servicio ----------
s("channel_name", "Conexión con la Vita", "Connection with the Vita", "Connexion avec la Vita",
  "Verbindung mit der Vita", "Connessione con la Vita")
s("notif_sound_suffix", "%1$s · sonido por la Vita", "%1$s · sound on the Vita", "%1$s · son sur la Vita",
  "%1$s · Ton über die Vita", "%1$s · audio dalla Vita")

# ---------- Agenda ----------
s("agenda_desc", "Las notas salen en la app Agenda de la Vita, con su color en el calendario.",
  "Notes show up in the Vita's Calendar app, with their colour on the calendar.",
  "Les notes apparaissent dans l'app Agenda de la Vita, avec leur couleur dans le calendrier.",
  "Die Notizen erscheinen in der Kalender-App der Vita, mit ihrer Farbe im Kalender.",
  "Le note compaiono nell'app Agenda della Vita, con il loro colore nel calendario.")
s("today", "Hoy", "Today", "Aujourd'hui", "Heute", "Oggi")
s("fc_press_start", "Pulsa «Iniciar» en la pantalla principal para tener el pronóstico.",
  "Tap “Start” on the main screen to get the forecast.",
  "Appuyez sur « Démarrer » sur l'écran principal pour avoir les prévisions.",
  "Tippe auf dem Hauptbildschirm auf „Starten“, um die Vorhersage zu bekommen.",
  "Tocca «Avvia» nella schermata principale per avere le previsioni.")
s("fc_past", "Día pasado: sin pronóstico.", "Past day: no forecast.", "Jour passé : pas de prévisions.",
  "Vergangener Tag: keine Vorhersage.", "Giorno passato: nessuna previsione.")
s("fc_none", "Aún no hay pronóstico para ese día (llega hasta unos 15 días).",
  "No forecast for that day yet (it covers about 15 days).",
  "Pas encore de prévisions pour ce jour (elles couvrent environ 15 jours).",
  "Noch keine Vorhersage für diesen Tag (sie reicht etwa 15 Tage).",
  "Ancora nessuna previsione per quel giorno (arrivano fino a circa 15 giorni).")
s("no_notes_day", "Sin notas este día.", "No notes on this day.", "Aucune note ce jour-là.",
  "Keine Notizen an diesem Tag.", "Nessuna nota in questo giorno.")
s("add_note", "Añadir nota", "Add note", "Ajouter une note", "Notiz hinzufügen", "Aggiungi nota")
s("note_title_hint", "Título (p. ej. Dentista)", "Title (e.g. Dentist)", "Titre (p. ex. Dentiste)",
  "Titel (z. B. Zahnarzt)", "Titolo (es. Dentista)")
s("note_details_hint", "Detalles (opcional)", "Details (optional)", "Détails (facultatif)", "Details (optional)",
  "Dettagli (facoltativo)")
s("all_day", "Todo el día", "All day", "Toute la journée", "Ganztägig", "Tutto il giorno")
s("color", "Color", "Colour", "Couleur", "Farbe", "Colore")
s("new_note", "Nueva nota", "New note", "Nouvelle note", "Neue Notiz", "Nuova nota")
s("edit_note", "Editar nota", "Edit note", "Modifier la note", "Notiz bearbeiten", "Modifica nota")
s("empty_note", "Nota vacía: no se ha guardado.", "Empty note: not saved.", "Note vide : non enregistrée.",
  "Leere Notiz: nicht gespeichert.", "Nota vuota: non salvata.")
s("cancel", "Cancelar", "Cancel", "Annuler", "Abbrechen", "Annulla")
s("delete", "Borrar", "Delete", "Supprimer", "Löschen", "Elimina")
s("delete_confirm", "¿Borrar «%1$s»?", "Delete “%1$s”?", "Supprimer « %1$s » ?", "„%1$s“ löschen?",
  "Eliminare «%1$s»?")
# Patrones de java.time para las fechas.
s("date_long", "EEEE, d 'de' MMMM", "EEEE, MMMM d", "EEEE d MMMM", "EEEE, d. MMMM", "EEEE d MMMM")
s("date_short", "d MMM yyyy", "MMM d, yyyy", "d MMM yyyy", "d. MMM yyyy", "d MMM yyyy")

# Tiempo (los mismos textos que la Vita)
s("wx_clear", "Despejado", "Clear", "Dégagé", "Klar", "Sereno")
s("wx_partly", "Poco nuboso", "Partly cloudy", "Peu nuageux", "Leicht bewölkt", "Poco nuvoloso")
s("wx_cloudy", "Nublado", "Cloudy", "Nuageux", "Bewölkt", "Nuvoloso")
s("wx_fog", "Niebla", "Fog", "Brouillard", "Nebel", "Nebbia")
s("wx_drizzle", "Llovizna", "Drizzle", "Bruine", "Nieselregen", "Pioviggine")
s("wx_rain", "Lluvia", "Rain", "Pluie", "Regen", "Pioggia")
s("wx_snow", "Nieve", "Snow", "Neige", "Schnee", "Neve")
s("wx_showers", "Chubascos", "Showers", "Averses", "Schauer", "Rovesci")
s("wx_snow_showers", "Chubascos de nieve", "Snow showers", "Averses de neige", "Schneeschauer", "Rovesci di neve")
s("wx_storm", "Tormenta", "Thunderstorm", "Orage", "Gewitter", "Temporale")

a("weekday_letters", list("LMXJVSD"), list("MTWTFSS"), list("LMMJVSD"), list("MDMDFSS"), list("LMMGVSD"))
a("note_colors",
  ["Verde", "Azul", "Rojo", "Naranja", "Amarillo", "Morado", "Rosa", "Gris"],
  ["Green", "Blue", "Red", "Orange", "Yellow", "Purple", "Pink", "Grey"],
  ["Vert", "Bleu", "Rouge", "Orange", "Jaune", "Violet", "Rose", "Gris"],
  ["Grün", "Blau", "Rot", "Orange", "Gelb", "Lila", "Rosa", "Grau"],
  ["Verde", "Blu", "Rosso", "Arancione", "Giallo", "Viola", "Rosa", "Grigio"])

# ---------- Ajustes ----------
s("set_language", "Idioma", "Language", "Langue", "Sprache", "Lingua")
s("set_units", "Unidades", "Units", "Unités", "Einheiten", "Unità")
s("set_metric", "Kilómetros (km/h)", "Kilometres (km/h)", "Kilomètres (km/h)", "Kilometer (km/h)",
  "Chilometri (km/h)")
s("set_imperial", "Millas (mph)", "Miles (mph)", "Miles (mph)", "Meilen (mph)", "Miglia (mph)")
s("set_temp", "Temperatura", "Temperature", "Température", "Temperatur", "Temperatura")
s("set_clock", "Reloj", "Clock", "Horloge", "Uhr", "Orologio")
s("set_24h", "24 horas", "24-hour", "24 heures", "24 Stunden", "24 ore")
s("set_12h", "12 horas (AM/PM)", "12-hour (AM/PM)", "12 heures (AM/PM)", "12 Stunden (AM/PM)", "12 ore (AM/PM)")
s("set_sync_note",
  "Se comparten con la Vita: si los cambias aquí o en la Vita, cambian en los dos al conectarse.",
  "Shared with the Vita: change them here or on the Vita and both update when they connect.",
  "Partagés avec la Vita : modifiez-les ici ou sur la Vita, les deux se mettent à jour à la connexion.",
  "Werden mit der Vita geteilt: Ändere sie hier oder auf der Vita, beim Verbinden übernehmen beide die Änderung.",
  "Condivise con la Vita: cambiale qui o sulla Vita e si aggiornano entrambe quando si collegano.")
s("set_version", "Versión %1$s", "Version %1$s", "Version %1$s", "Version %1$s", "Versione %1$s")


def esc(t):
    t = t.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")
    t = t.replace("\\", "\\\\").replace("'", "\\'").replace('"', '\\"').replace("\n", "\\n")
    if t[:1] in "@?":
        t = "\\" + t
    return t


def main(res_dir):
    for lang in LANGS:
        out = ['<?xml version="1.0" encoding="utf-8"?>',
               "<!-- Generado por tools/gen_strings.py: no editar a mano. -->",
               "<resources>"]
        if lang == "en":
            out.append('    <string name="app_name" translatable="false">VitaCar</string>')
        for key, v in S.items():
            extra = ' formatted="false"' if key.startswith("date_") else ""
            out.append(f'    <string name="{key}"{extra}>{esc(v[lang])}</string>')
        for key, v in A.items():
            out.append(f'    <string-array name="{key}">')
            out += [f"        <item>{esc(x)}</item>" for x in v[lang]]
            out.append("    </string-array>")
        out.append("</resources>")
        d = os.path.join(res_dir, FOLDER[lang])
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "strings.xml"), "w", encoding="utf-8") as f:
            f.write("\n".join(out) + "\n")
    print(len(S), "textos,", len(A), "listas")


if __name__ == "__main__":
    main(sys.argv[1])
