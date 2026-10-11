/* Textos de la Vita: X(id, español, inglés, francés, alemán, italiano).
 * Se incluye desde i18n.h (enum) e i18n.c (tabla); no tiene #pragma once a propósito.
 * Los botones del móvil que se citan («Iniciar», «Agenda») deben coincidir con su strings.xml. */

/* Apps */
X(S_APP_MUSIC,    "Música",   "Music",    "Musique",   "Musik",         "Musica")
X(S_APP_MAPS,     "Mapas",    "Maps",     "Cartes",    "Karten",        "Mappe")
X(S_APP_PHONE,    "Teléfono", "Phone",    "Téléphone", "Telefon",       "Telefono")
X(S_APP_MESSAGES, "Mensajes", "Messages", "Messages",  "Nachrichten",   "Messaggi")
X(S_APP_AGENDA,   "Agenda",   "Calendar", "Agenda",    "Kalender",      "Agenda")
X(S_APP_WEATHER,  "Tiempo",   "Weather",  "Météo",     "Wetter",        "Meteo")
X(S_APP_SETTINGS, "Ajustes",  "Settings", "Réglages",  "Einstellungen", "Impostazioni")

/* Comunes */
X(S_PHONE,        "Móvil",     "Phone",      "Mobile",     "Handy",      "Telefono")
X(S_CONNECTED,    "Conectado", "Connected",  "Connecté",   "Verbunden",  "Connesso")
X(S_SEARCHING,    "Buscando…", "Searching…", "Recherche…", "Suche…",     "Ricerca…")
X(S_NO_WIFI,      "Sin WiFi",  "No WiFi",    "Pas de WiFi", "Kein WLAN", "Nessun WiFi")
X(S_CHARGING,     " (cargando)", " (charging)", " (en charge)", " (lädt)", " (in carica)")
X(S_WIFI_NETWORK, "Red WiFi",  "WiFi network", "Réseau WiFi", "WLAN",    "Rete WiFi")

/* Barra de ayuda */
X(S_HINT_HOME,     "O  inicio", "O  home", "O  accueil", "O  Start", "O  home")
X(S_HINT_MUSIC,    "X  pulsar     L / R  cambiar pista     O  inicio",
                   "X  press     L / R  change track     O  home",
                   "X  appuyer     L / R  changer de piste     O  accueil",
                   "X  drücken     L / R  Titel wechseln     O  Start",
                   "X  premi     L / R  cambia brano     O  home")
X(S_HINT_MSG_LIST, "X  abrir     O  inicio", "X  open     O  home", "X  ouvrir     O  accueil",
                   "X  öffnen     O  Start", "X  apri     O  home")
X(S_HINT_MSG_REPLY, "X  responder     O  volver a la lista", "X  reply     O  back to list",
                    "X  répondre     O  retour à la liste", "X  antworten     O  zurück zur Liste",
                    "X  rispondi     O  torna all'elenco")
X(S_HINT_MSG_PRESS, "X  pulsar     O  volver a la lista", "X  press     O  back to list",
                    "X  appuyer     O  retour à la liste", "X  drücken     O  zurück zur Liste",
                    "X  premi     O  torna all'elenco")
X(S_HINT_WEATHER,  "Datos: Open-Meteo     O  inicio", "Data: Open-Meteo     O  home",
                   "Données : Open-Meteo     O  accueil", "Daten: Open-Meteo     O  Start",
                   "Dati: Open-Meteo     O  home")
X(S_HINT_PHONE,    "Las llamadas entrantes aparecerán en pantalla     O  inicio",
                   "Incoming calls will appear on screen     O  home",
                   "Les appels entrants s'afficheront à l'écran     O  accueil",
                   "Eingehende Anrufe erscheinen auf dem Bildschirm     O  Start",
                   "Le chiamate in arrivo appariranno sullo schermo     O  home")
X(S_HINT_AGENDA,   "L / R  mes     X  hoy     O  inicio", "L / R  month     X  today     O  home",
                   "L / R  mois     X  aujourd'hui     O  accueil", "L / R  Monat     X  heute     O  Start",
                   "L / R  mese     X  oggi     O  home")
X(S_HINT_SETTINGS, "Cruceta  elegir y cambiar     O  inicio", "D-pad  choose and change     O  home",
                   "Croix  choisir et modifier     O  accueil", "Steuerkreuz  wählen und ändern     O  Start",
                   "Croce  scegli e cambia     O  home")

/* Llamadas */
X(S_CALL_INCOMING, "Llamada entrante", "Incoming call", "Appel entrant", "Eingehender Anruf", "Chiamata in arrivo")
X(S_CALL_HIDDEN,   "Número oculto", "Unknown number", "Numéro masqué", "Unbekannte Nummer", "Numero privato")
X(S_CALL_DECLINE,  "Rechazar", "Decline", "Refuser", "Ablehnen", "Rifiuta")
X(S_CALL_ANSWER,   "Contestar", "Answer", "Répondre", "Annehmen", "Rispondi")
X(S_CALL_DECLINED, "Llamada rechazada", "Call declined", "Appel refusé", "Anruf abgelehnt", "Chiamata rifiutata")
X(S_CALL_ANSWERING, "Contestando…", "Answering…", "Réponse…", "Wird angenommen…", "Risposta in corso…")
X(S_CALL_IN_CALL,  "En llamada", "In call", "En appel", "Im Gespräch", "In chiamata")
X(S_CALL_ONGOING,  "Llamada en curso", "Call in progress", "Appel en cours", "Laufender Anruf", "Chiamata in corso")
X(S_CALL_HANGUP,   "Colgar", "Hang up", "Raccrocher", "Auflegen", "Riaggancia")
X(S_CALL_HANGING_UP, "Colgando…", "Hanging up…", "Raccrochage…", "Wird aufgelegt…", "Riaggancio…")

/* Teléfono: estado de la conexión */
X(S_PH_SOURCE_MANUAL, "IP de phone_ip.txt", "IP from phone_ip.txt", "IP de phone_ip.txt", "IP aus phone_ip.txt", "IP da phone_ip.txt")
X(S_PH_SOURCE_REPLY,  "respuesta del móvil", "phone's reply", "réponse du téléphone", "Antwort des Handys", "risposta del telefono")
X(S_PH_SOURCE_GATEWAY, "puerta de enlace", "gateway", "passerelle", "Gateway", "gateway")
X(S_PH_DISC_LINE,  "Vita %s  ·  preguntas %d  ·  respuestas %d", "Vita %s  ·  queries %d  ·  replies %d",
                   "Vita %s  ·  requêtes %d  ·  réponses %d", "Vita %s  ·  Anfragen %d  ·  Antworten %d",
                   "Vita %s  ·  richieste %d  ·  risposte %d")
X(S_PH_TRYING,     "Probando: %s", "Trying: %s", "Essai : %s", "Versuche: %s", "Provo: %s")
X(S_PH_TRYING_ERR, "Probando: %s  ·  error de red 0x%08X", "Trying: %s  ·  network error 0x%08X",
                   "Essai : %s  ·  erreur réseau 0x%08X", "Versuche: %s  ·  Netzwerkfehler 0x%08X",
                   "Provo: %s  ·  errore di rete 0x%08X")
X(S_PH_LOOKING,    "Buscando el móvil…", "Looking for the phone…", "Recherche du téléphone…", "Suche das Handy…", "Cerco il telefono…")
X(S_PH_OPEN_APP,   "Abre VitaCar en el móvil y pulsa «Iniciar»", "Open VitaCar on your phone and tap “Start”",
                   "Ouvrez VitaCar sur le téléphone et appuyez sur « Démarrer »",
                   "Öffne VitaCar auf dem Handy und tippe auf „Starten“", "Apri VitaCar sul telefono e tocca «Avvia»")
X(S_PH_NO_NETWORK, "La Vita no está conectada a ninguna red", "The Vita isn't connected to any network",
                   "La Vita n'est connectée à aucun réseau", "Die Vita ist mit keinem Netzwerk verbunden",
                   "La Vita non è connessa a nessuna rete")
X(S_PH_BATTERY,    "Batería del móvil", "Phone battery", "Batterie du téléphone", "Handy-Akku", "Batteria del telefono")
X(S_PH_IP,         "IP del móvil", "Phone IP", "IP du téléphone", "Handy-IP", "IP del telefono")
X(S_PH_STEP1,      "1.  Conecta el móvil y la Vita a la misma WiFi de 2,4 GHz (casa, punto de acceso…).",
                   "1.  Connect the phone and the Vita to the same 2.4 GHz WiFi (home, hotspot…).",
                   "1.  Connectez le téléphone et la Vita au même WiFi 2,4 GHz (maison, partage de connexion…).",
                   "1.  Verbinde Handy und Vita mit demselben 2,4-GHz-WLAN (Zuhause, Hotspot…).",
                   "1.  Collega il telefono e la Vita alla stessa WiFi a 2,4 GHz (casa, hotspot…).")
X(S_PH_STEP2,      "2.  En la Vita: Ajustes › Red › Configuración de Wi-Fi › conéctate a esa red.",
                   "2.  On the Vita: Settings › Network › Wi-Fi Settings › join that network.",
                   "2.  Sur la Vita : Paramètres › Réseau › Paramètres Wi-Fi › connectez-vous à ce réseau.",
                   "2.  Auf der Vita: Einstellungen › Netzwerk › WLAN-Einstellungen › mit diesem Netz verbinden.",
                   "2.  Sulla Vita: Impostazioni › Rete › Impostazioni Wi-Fi › connettiti a quella rete.")
X(S_PH_STEP3,      "3.  Abre VitaCar en el móvil y pulsa «Iniciar». Se conectará solo.",
                   "3.  Open VitaCar on your phone and tap “Start”. It will connect by itself.",
                   "3.  Ouvrez VitaCar sur le téléphone et appuyez sur « Démarrer ». La connexion est automatique.",
                   "3.  Öffne VitaCar auf dem Handy und tippe auf „Starten“. Es verbindet sich von selbst.",
                   "3.  Apri VitaCar sul telefono e tocca «Avvia». Si collegherà da solo.")

/* Música */
X(S_MUSIC_NOTHING, "Nada sonando", "Nothing playing", "Aucune lecture", "Keine Wiedergabe", "Niente in riproduzione")
X(S_MUSIC_PLAY_HINT, "Pon música en el móvil (Spotify, YouTube Music…) y aparecerá aquí.",
                     "Play music on your phone (Spotify, YouTube Music…) and it will show up here.",
                     "Lancez de la musique sur le téléphone (Spotify, YouTube Music…) et elle apparaîtra ici.",
                     "Spiel Musik auf dem Handy ab (Spotify, YouTube Music…), dann erscheint sie hier.",
                     "Metti musica sul telefono (Spotify, YouTube Music…) e apparirà qui.")
X(S_MUSIC_CONNECT, "Conecta el móvil para controlar su música desde aquí.",
                   "Connect your phone to control its music from here.",
                   "Connectez le téléphone pour contrôler sa musique d'ici.",
                   "Verbinde das Handy, um seine Musik von hier zu steuern.",
                   "Collega il telefono per controllarne la musica da qui.")

/* Mensajes */
X(S_REPLY1_LABEL, "Conduciendo", "Driving", "Je conduis", "Fahre gerade", "Sto guidando")
X(S_REPLY1_TEXT,  "Estoy conduciendo, te escribo luego.", "I'm driving, I'll text you later.",
                  "Je conduis, je t'écris plus tard.", "Ich fahre gerade, ich schreibe dir später.",
                  "Sto guidando, ti scrivo dopo.")
X(S_REPLY2_LABEL, "Llego en 10 min", "There in 10 min", "Là dans 10 min", "In 10 Min. da", "Arrivo in 10 min")
X(S_REPLY2_TEXT,  "Llego en 10 minutos.", "I'll be there in 10 minutes.", "J'arrive dans 10 minutes.",
                  "Bin in 10 Minuten da.", "Arrivo tra 10 minuti.")
X(S_REPLY3_LABEL, "Vale", "OK", "OK", "OK", "Ok")
X(S_REPLY3_TEXT,  "Vale", "OK", "OK", "OK", "Ok")
X(S_MSG_SENT,     "Respuesta enviada", "Reply sent", "Réponse envoyée", "Antwort gesendet", "Risposta inviata")
X(S_MSG_DELETED,  "Mensaje borrado", "Message deleted", "Message supprimé", "Nachricht gelöscht", "Messaggio eliminato")
X(S_MSG_DELETE,   "Borrar", "Delete", "Supprimer", "Löschen", "Elimina")
X(S_MSG_EMPTY,    "Sin mensajes", "No messages", "Aucun message", "Keine Nachrichten", "Nessun messaggio")
X(S_MSG_EMPTY_HINT, "Las notificaciones del móvil aparecerán aquí.", "Your phone's notifications will appear here.",
                    "Les notifications du téléphone apparaîtront ici.",
                    "Die Benachrichtigungen des Handys erscheinen hier.",
                    "Le notifiche del telefono appariranno qui.")
X(S_MSG_CONNECT,  "Conecta el móvil para ver sus notificaciones.", "Connect your phone to see its notifications.",
                  "Connectez le téléphone pour voir ses notifications.",
                  "Verbinde das Handy, um seine Benachrichtigungen zu sehen.",
                  "Collega il telefono per vederne le notifiche.")

/* Tiempo */
X(S_WX_CLEAR,      "Despejado", "Clear", "Dégagé", "Klar", "Sereno")
X(S_WX_PARTLY,     "Poco nuboso", "Partly cloudy", "Peu nuageux", "Leicht bewölkt", "Poco nuvoloso")
X(S_WX_CLOUDY,     "Nublado", "Cloudy", "Nuageux", "Bewölkt", "Nuvoloso")
X(S_WX_FOG,        "Niebla", "Fog", "Brouillard", "Nebel", "Nebbia")
X(S_WX_DRIZZLE,    "Llovizna", "Drizzle", "Bruine", "Nieselregen", "Pioviggine")
X(S_WX_RAIN,       "Lluvia", "Rain", "Pluie", "Regen", "Pioggia")
X(S_WX_SNOW,       "Nieve", "Snow", "Neige", "Schnee", "Neve")
X(S_WX_SHOWERS,    "Chubascos", "Showers", "Averses", "Schauer", "Rovesci")
X(S_WX_SNOW_SHOWERS, "Chubascos de nieve", "Snow showers", "Averses de neige", "Schneeschauer", "Rovesci di neve")
X(S_WX_STORM,      "Tormenta", "Thunderstorm", "Orage", "Gewitter", "Temporale")
X(S_WX_BRIDGE,     "No disponible con iPhone (el puente no tiene internet).",
                   "Not available with iPhone (the bridge has no internet).",
                   "Indisponible avec l'iPhone (le pont n'a pas internet).",
                   "Mit iPhone nicht verfügbar (die Brücke hat kein Internet).",
                   "Non disponibile con iPhone (il bridge non ha internet).")
X(S_WX_WAITING,    "Esperando datos del móvil…", "Waiting for data from the phone…",
                   "En attente des données du téléphone…", "Warte auf Daten vom Handy…",
                   "In attesa dei dati dal telefono…")
X(S_WX_CONNECT,    "Conecta el móvil para ver el tiempo.", "Connect your phone to see the weather.",
                   "Connectez le téléphone pour voir la météo.", "Verbinde das Handy, um das Wetter zu sehen.",
                   "Collega il telefono per vedere il meteo.")
X(S_WX_YOUR_PLACE, "Tu ubicación", "Your location", "Votre position", "Dein Standort", "La tua posizione")
X(S_WX_MAX_MIN,    "Máx. %d°   Mín. %d°", "High %d°   Low %d°", "Max %d°   Min %d°", "Max. %d°   Min. %d°", "Max %d°   Min %d°")

/* Agenda */
X(S_AG_TODAY,      "Hoy", "Today", "Aujourd'hui", "Heute", "Oggi")
X(S_AG_TOMORROW,   "Mañana", "Tomorrow", "Demain", "Morgen", "Domani")
X(S_AG_FC_BRIDGE,  "Pronóstico no disponible con iPhone", "Forecast not available with iPhone",
                   "Prévisions indisponibles avec l'iPhone", "Vorhersage mit iPhone nicht verfügbar",
                   "Previsioni non disponibili con iPhone")
X(S_AG_FC_PAST,    "Día pasado: sin pronóstico", "Past day: no forecast", "Jour passé : pas de prévisions",
                   "Vergangener Tag: keine Vorhersage", "Giorno passato: nessuna previsione")
X(S_AG_FC_NONE,    "Aún sin pronóstico para ese día", "No forecast for that day yet",
                   "Pas encore de prévisions pour ce jour", "Noch keine Vorhersage für diesen Tag",
                   "Ancora nessuna previsione per quel giorno")
X(S_AG_ONE_NOTE,   "1 nota", "1 note", "1 note", "1 Notiz", "1 nota")
X(S_AG_N_NOTES,    "%d notas", "%d notes", "%d notes", "%d Notizen", "%d note")
X(S_AG_NO_NOTES,   "Sin notas", "No notes", "Aucune note", "Keine Notizen", "Nessuna nota")
X(S_AG_ADD_HINT,   "Añádelas desde la app del móvil, en «Agenda».", "Add them from the phone app, in “Calendar”.",
                   "Ajoutez-les depuis l'app du téléphone, dans « Agenda ».",
                   "Füge sie in der Handy-App unter „Kalender“ hinzu.",
                   "Aggiungile dall'app del telefono, in «Agenda».")
X(S_AG_MORE,       "y %d más en el móvil", "and %d more on the phone", "et %d de plus sur le téléphone",
                   "und %d weitere auf dem Handy", "e altre %d sul telefono")
X(S_AG_NOTE,       "Nota", "Note", "Note", "Notiz", "Nota")

/* Mapas */
X(S_MAP_BRIDGE,    "Con iPhone no hay ubicación: el puente no tiene GPS", "No location with iPhone: the bridge has no GPS",
                   "Pas de position avec l'iPhone : le pont n'a pas de GPS",
                   "Mit iPhone kein Standort: die Brücke hat kein GPS",
                   "Nessuna posizione con iPhone: il bridge non ha GPS")
X(S_MAP_WAITING,   "Esperando la ubicación del móvil…", "Waiting for the phone's location…",
                   "En attente de la position du téléphone…", "Warte auf den Standort des Handys…",
                   "In attesa della posizione del telefono…")
X(S_MAP_CONNECT,   "Conecta el móvil para ver tu posición", "Connect your phone to see your position",
                   "Connectez le téléphone pour voir votre position",
                   "Verbinde das Handy, um deine Position zu sehen",
                   "Collega il telefono per vedere la tua posizione")
X(S_MAP_ARRIVE,    "Llegada %s · %s", "Arrive %s · %s", "Arrivée %s · %s", "Ankunft %s · %s", "Arrivo %s · %s")
X(S_MAP_ARRIVED,   "Has llegado a tu destino", "You have arrived", "Vous êtes arrivé",
                   "Du hast dein Ziel erreicht", "Sei arrivato a destinazione")
X(S_MAP_OSM,       "© colaboradores de OpenStreetMap", "© OpenStreetMap contributors",
                   "© contributeurs d'OpenStreetMap", "© OpenStreetMap-Mitwirkende",
                   "© collaboratori di OpenStreetMap")

/* Ajustes */
X(S_SET_LANGUAGE,  "Idioma", "Language", "Langue", "Sprache", "Lingua")
X(S_SET_UNITS,     "Unidades", "Units", "Unités", "Einheiten", "Unità")
X(S_SET_METRIC,    "Kilómetros (km/h)", "Kilometres (km/h)", "Kilomètres (km/h)", "Kilometer (km/h)", "Chilometri (km/h)")
X(S_SET_IMPERIAL,  "Millas (mph)", "Miles (mph)", "Miles (mph)", "Meilen (mph)", "Miglia (mph)")
X(S_SET_TEMP,      "Temperatura", "Temperature", "Température", "Temperatur", "Temperatura")
X(S_SET_CLOCK,     "Reloj", "Clock", "Horloge", "Uhr", "Orologio")
X(S_SET_24H,       "24 horas", "24-hour", "24 heures", "24 Stunden", "24 ore")
X(S_SET_12H,       "12 horas", "12-hour", "12 heures", "12 Stunden", "12 ore")
X(S_SET_VITA_BATTERY, "Batería de la Vita", "Vita battery", "Batterie de la Vita", "Vita-Akku", "Batteria della Vita")
X(S_SET_SOUND,     "Sonido", "Sound", "Son", "Ton", "Audio")
X(S_SET_SOUND_PHONE, "Por el móvil", "On the phone", "Sur le téléphone", "Über das Handy", "Dal telefono")
X(S_SET_SOUND_VITA, "Por la Vita", "On the Vita", "Sur la Vita", "Über die Vita", "Dalla Vita")
X(S_SET_SOUND_LOADING, "Por la Vita (cargando…)", "On the Vita (loading…)", "Sur la Vita (chargement…)",
                       "Über die Vita (lädt…)", "Dalla Vita (caricamento…)")
X(S_SET_VERSION,   "Versión", "Version", "Version", "Version", "Versione")
X(S_SET_BRIDGE_SCREEN, "Pantalla de la placa", "Bridge screen", "Écran du pont", "Bridge-Bildschirm", "Schermo del bridge")
X(S_BRIDGE_SPEED,  "Velocidad", "Speed", "Vitesse", "Geschwindigkeit", "Velocità")
X(S_BRIDGE_STATUS, "Estado", "Status", "État", "Status", "Stato")
X(S_SET_SYNC_NOTE, "Se comparten con el móvil", "Shared with the phone", "Partagés avec le téléphone",
                   "Werden mit dem Handy geteilt", "Condivise con il telefono")
