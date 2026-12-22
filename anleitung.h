#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarte Spardose Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Die Smarte Spardose Pro ist eine intelligente, vollständig lokal im Heimnetz arbeitende Spardose auf Basis eines Wemos D1 Mini (ESP8266) und eines programmierbaren elektronischen Münzprüfers. Eingeworfene Euro-Münzen (10 ct, 20 ct, 50 ct, 1 €, 2 €) sowie im Web-Dashboard verbuchte Geldscheine (5 €, 10 €, 20 €, 50 €) werden automatisch gezählt und dauerhaft im internen Speicher (EEPROM) gesichert – selbst bei einem Stromausfall bleiben Kontostand, Stückzahlen, PIN-Code, Spar-Serie und Historie erhalten.

Highlights & Ausstattung
• Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://spardose.local) zur Festlegung von Passwort, Sparziel, Schubladen-PIN, optionalem Startbetrag und Push-Kanal.
• Lokale Bedienung (8 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106) mit Drehgeber (Rotary Encoder), zufälligen Startbildschirmen (bootscreen.h), direkter PIN-Entriegelung der Schublade, vollständiger Münz- & Schein-Statistik, direkter Umschaltung zwischen 3 Spar-Töpfen, interaktivem Spar-Spiel („Daily Quest“) und akustischem Feedback über einen Piezo-Buzzer inklusive Jackpot-Melodien (Super Mario / Tetris bei 2-Euro-Münzen).
• Smartes Web-Dashboard (http://spardose.local): Live-Datum & Uhrzeit, Live-Kontostand, Fortschrittsbalken, automatische Sparziel-Prognose, Spar-Serie („Daily Streak“) in Tagen, Monats-Sparziel samt 6-Monats-Balkendiagramm, 3 benannte Spar-Töpfe (Unterkonten) mit Fokus- oder prozentualem Split-Modus samt Topf-Umbuchung, prozentualer Schubladen-Füllstand, Münz- und Schein-Übersicht, elektronische Schubladen-Entriegelung, PIN-Änderung, Wechselgeld-Rechner & Topf-Entnahme-Funktion, Historie der letzten 10 Buchungen (Einwürfe & Entnahmen), CSV-/Excel-Export, JSON-Backup & Restore sowie passwortgeschützte Einstellungen.
• Flexible Push-Mitteilungen (ntfy.sh oder eigener ntfy-Server): Sofortige Benachrichtigung bei jedem Münz- und Schein-Einwurf, beim Knacken von Meilensteinen (10 € bis 500 €) und des Sparziels, bei 2-Euro-Jackpots, ab 90 % Schubladen-Füllstand, beim Entriegeln, bei Einstellungs-/Passwort-Änderungen sowie nach 7 Tagen ohne Einwurf (Spar-Reminder).
• WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Spardose-Setup / IP: http://192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) inklusive Nachtruhe (Standard: 22:00–07:00 Uhr) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: Firmware flashen & WLAN verbinden (WiFiManager)
1. Flashe den Sketch ohne vorherige Code-Anpassung auf deinen Wemos D1 Mini (ESP8266) – ziehe dabei die TX-Leitung des Servos kurz ab.
2. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Spardose-Setup“.
3. Verbinde dich mit deinem Smartphone oder PC mit „Spardose-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 2: Ersteinrichtung im Browser (Setup-Assistent)
1. Sobald die Spardose mit deinem WLAN verbunden ist, zeigt das OLED-Display den Hinweis „Ersteinrichtung: http://spardose.local“.
2. Öffne http://spardose.local im Browser – es erscheint automatisch der Einrichtungs-Assistent:
   • Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
   • Bestimme dein Sparziel in Euro (Standard: 100 €).
   • Wähle deinen 4-stelligen PIN-Code für die Schublade (0001–9999, Standard: 1234).
   • Optional: Trage einen vorhandenen Startbetrag in Euro ein.
   • Optional: Hinterlege deinen persönlichen ntfy-Kanalnamen (Topic) sowie die ntfy-Server-Adresse (Standard: http://ntfy.sh oder dein lokaler Heimserver).
3. Klicke auf „Einrichtung abschließen & starten“ – alle Daten werden dauerhaft im EEPROM gespeichert und das normale Web-Dashboard öffnet sich.

Schritt 3: Smartphone-Benachrichtigungen (ntfy)
1. Installiere die kostenlose App ntfy (Android / iOS) und erlaube Push-Benachrichtigungen.
2. Tippe in der App auf + (Thema abonnieren) und wähle deinen Server (Standard: http://ntfy.sh oder deinen lokalen ntfy-Server).
3. Trage deinen im Setup gewählten Kanalnamen (Topic) ein und bestätige mit „Abonnieren“.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 5 Sekunden einen zufälligen Startbildschirm (Sparschwein, Tresor oder Maker-Zahnrad) mit dem ML-Logo unten rechts. Nach 30 Sekunden Inaktivität schaltet sich das Display automatisch ab – ein kurzer Dreh oder Klick weckt es sofort wieder auf.
Durch Drehen wechselst du zwischen den 8 Menü-Ansichten (oben links wird die aktuelle Uhrzeit und oben rechts das Datum eingeblendet):
1. GUTHABEN (Hauptansicht): Zeigt den aktuellen Gesamtbetrag in Euro, den Fortschrittsbalken sowie das Sparziel in Prozent. Ab 90 % Schubladen-Füllstand (Ultraschall HC-SR04) wechselt die Überschrift auf „VOLL!“ und es wird eine Push-Warnung gesendet.
2. STATISTIK: Zeigt oben die Stückzahl der Münzen (2E, 1E, 50ct, 20ct, 10ct) und unten die Stückzahl der verbuchten Geldscheine (5E, 10E, 20E, 50E).
3. SPARZIEL (3 Spar-Töpfe): Zeigt im Fokus-Modus den aktuell ausgewählten Spar-Topf mit Name, Cent-genauem Stand, Zielbetrag, Prozentwert und breitem Fortschrittsbalken an (ein Klick wechselt direkt zum nächsten aktiven Topf und aktualisiert die Status-LED). Im Auto-Split-Modus werden alle 3 Töpfe kompakt untereinander samt eigenem Mini-Fortschrittsbalken dargestellt.
4. TÖNE: Klick schaltet die akustischen Signale dauerhaft AN oder AUS.
5. LEEREN (Reset mit Schutzabfrage & PIN-Code): Klick öffnet die Sicherheitsabfrage („Wirklich löschen?“). Nach Wahl von [ JA ] und Eingabe deines 4-stelligen PIN-Codes werden Guthaben, Münz- & Schein-Statistik, Spar-Serie und Historie auf 0,00 € zurückgesetzt.
6. WLAN-INFO: Zeigt http://spardose.local, die aktuelle IP-Adresse, die WLAN-Signalstärke in dBm inklusive 4-Ring-Fächersymbol sowie rechts ein Smartphone-Symbol mit Häkchen bei aktiver Browser-Verbindung.
7. ENTRIEGELN (PIN-Code am Gerät): Klick startet die 4-stellige PIN-Eingabe. Bei richtiger PIN öffnet der SG90-Servo die Münzschublade für 10 Sekunden und sendet eine Push-Mitteilung.
8. QUEST (Spar-Spiel): Zeigt eine zufällige Tages-Sparaufgabe an. Ein Klick würfelt jederzeit eine neue Aufgabe.

4. Bedienung über das Web-Dashboard & OTA-Updates
Öffne im Browser http://spardose.local (oder die auf Seite 6 angezeigte IP-Adresse):
• Datum, Guthaben, Prognose, Spar-Serie & Füllstand: Zeigt oben Live-Datum und Uhrzeit, das Guthaben, den Fortschrittsbalken, den prozentualen Füllstand der Schublade (inklusive rotem Warnbanner ab 90 %), die Sparziel-Prognose (Ø €/Tag & Zieldatum) sowie deine aktuelle Spar-Serie („Daily Streak“) in Tagen.
• Monats-Sparziel & 6-Monats-Trend: Zeigt deinen Fortschritt für das persönliche Monats-Sparziel (Standard: 50,00 €) sowie ein 6-Monats-Balkendiagramm der monatlichen Einzahlungen (bleibt auch beim Leeren der Schublade erhalten).
• Münz-Übersicht & Schein-Einwurf: Listet alle eingeworfenen Münzen sowie alle verbuchten Scheine (5 €, 10 €, 20 €, 50 €) mit Stückzahl auf und bietet vier Schnellwahl-Buttons (+ 5 €, + 10 €, + 20 €, + 50 €) zum Hinzufügen von Geldscheinen.
• Letzte Einwürfe & CSV-/Excel-Export: Zeigt die letzten 10 Einwürfe mit Zeitstempel. Über den roten Button „Als CSV Datei speichern“ direkt darunter lädst du die Historie als Excel-kompatible .csv-Datei (spardose_historie.csv) herunter.
• Einheitliche Button-Farben & Rückmeldung: Alle Bedienungs- und Aktions-Buttons sind Blau, alle Speicher-, Sicherungs- und Einzahlungs-Buttons Grün, alle CSV-Export- und Reset-Buttons Rot, der Passwort-Ändern-Button Pink und der Neustart-Button Lila gestaltet; beim Anklicken bestätigen die Buttons ihre Ausführung direkt auf der Schaltfläche (z. B. „Gespeichert ✓“).
• Passwortgeschützte Einstellungen:
  • Einstellungen entsperren: Alle Konfigurationsfelder sind durch dein im Setup festgelegtes Admin- / OTA-Passwort geschützt und werden erst nach Eingabe und Klick auf „Entsperren“ freigeschaltet.
  • Startbetrag, Sparziel & Schubladen-PIN: Setze den aktuellen Kontostand manuell (z. B. nach einer Zählung), passe das Sparziel in Euro an oder lege einen neuen 4-stelligen PIN-Code (0001–9999) für die direkte Entriegelung am Gerät fest.
  • Monats-Sparziel, Wechselgeld-Rechner & Entnahme: Lege dein persönliches Monats-Sparziel in Euro fest oder nutze den Wechselgeld-Rechner (Schein-Einwurf minus Entnahme), um Rückgeld bzw. Entnahmen passwortgeschützt vom Guthaben abzuziehen und als Minus-Buchung (z. B. -15,00 €) in Historie und CSV-Export zu protokollieren.
  • Spar-Töpfe (Unterkonten) & Umbuchung: Verwalte bis zu 3 frei benennbare Spar-Töpfe (z. B. „Hauptziel“, „Technik & Hobby“, „Notgroschen“) mit jeweils eigenem Zielbetrag. Wähle wahlweise den Fokus-Modus (100 % jeder Einzahlung fließen in den ausgewählten Topf – direkt per Klick umschaltbar) oder den Split-Modus (automatische prozentuale Aufteilung jeder Einzahlung, z. B. 50 % / 30 % / 20 %). Guthaben lässt sich zudem jederzeit passwortgeschützt zwischen den drei Töpfen umbuchen (inkl. Protokollierung in Historie & CSV), und erreicht ein einzelner Topf 100 %, sendet die Spardose eine eigene Push-Benachrichtigung.
  • ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten & NTP-Zeitserver anpassen: Ändere jederzeit den ntfy-Kanalnamen (Topic), die Adresse des ntfy-Servers (Standard: http://ntfy.sh oder dein eigener lokaler Server), den Nachtruhe-Zeitraum (von–bis Uhr, Standard: 22–7 Uhr) sowie die Adresse des NTP-Zeitservers (Standard: pool.ntp.org oder dein Router) über ihre eigenen Speicher-Buttons direkt im Browser – jede Änderung wird dauerhaft im EEPROM gesichert und per Push-Mitteilung bestätigt.
  • Bedienung & Schublade: Schalte Piezo-Töne, Nachtruhe, ntfy-Push und die Status-LED (WS2812B) dauerhaft AN oder AUS, wähle über „LED: Gesamtziel / Aktiver Topf“, ob die LED den Gesamtfortschritt oder den Fortschritt des aktuell gewählten Topfes anzeigt, teste die Münz-Melodie über „Test-Ton“ oder lasse die LED über „LED-Test“ einmal die komplette Regenbogen-Farbskala durchlaufen, wecke das OLED-Display aus dem Standby über „Display aufwecken“ auf oder entriegle die Münzschublade per SG90-Servo über „Schublade öffnen (10s)“ (Notentriegelung bei Stromausfall: rechts hinten unten an der Gehäuseaußenseite durch das 2,5-mm-Loch das Ruderhorn mit einer Büroklammer nach vorne schieben).
  • Backup & Wiederherstellung (JSON): Mit „Einstellungen sichern“ lädst du alle gespeicherten EEPROM-Einstellungen sowie deinen Kontostand, Münz-/Schein-Stückzahlen, Spar-Serie und Historie als Datei (spardose_pro_backup.json) herunter. Über „Wiederherstellen“ wählst du eine gesicherte .json-Datei aus und schreibst alle Daten zurück ins EEPROM.
  • Admin / OTA Passwort ändern: Ändere direkt im Browser über den pinken Button „Passwort ändern“ dein gemeinsames Admin- und OTA-Passwort (4–31 Zeichen). Das neue Passwort wird sofort im EEPROM gespeichert, für ArduinoOTA sowie das direkte Browser-Update im laufenden Betrieb aktiviert und per ntfy-Push bestätigt.
  • Spardose leeren, Zurücksetzen & Neustart: Über die roten Buttons kannst du die Spardose auf 0,00 € leeren („Spardose leeren“ – inklusive optionaler Nachfrage, ob der 6-Monats-Trend ebenfalls auf 0,00 € zurückgesetzt werden soll), ausschließlich die WLAN-Zugangsdaten löschen („WLAN zurücksetzen“ – öffnet beim Neustart wieder den Hotspot „Spardose-Setup“) oder über „Werkseinstellungen (Setup)“ alle Konfigurationen sowie den Kontostand zurücksetzen und den Setup-Assistenten erneut starten. Der lila Button „ESP neu starten“ startet den Wemos D1 Mini bei Bedarf sauber neu.
  • Firmware-Update (.bin Datei) direkt im Browser: Über den blauen Button „Firmware-Update“ ganz unten in den entsperrten Einstellungen wählst du eine in der Arduino IDE exportierte .bin-Firmwaredatei (Sketch -> Kompilierte Binärdatei exportieren) direkt aus. Das Update wird im Hintergrund übertragen und der ESP8266 startet danach automatisch neu.
• Kabellose Firmware-Updates (ArduinoOTA): Künftige Code-Anpassungen können außerdem direkt aus der Arduino IDE über Werkzeuge -> Port -> Netzwerk-Ports (spardose @ lokale IP) per WLAN hochgeladen werden (OTA-Passwort = dein im Setup festgelegtes bzw. im Browser geändertes Admin-Passwort).
• Fußzeile (WLAN-Status, Easter-Egg & System-Diagnose): In der oberen Zeile der Fußzeile werden links die aktuelle WLAN-Empfangsstärke in Prozent und dBm inklusive farbigem 4-Balken-Symbol und rechts „Smarte Spardose Pro“ samt ML-Logo angezeigt; darunter stehen zentriert das π-Easter-Egg sowie die laufende System-Diagnose (Uptime, freier RAM und letzter Reset-Grund).

5. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)

A. Pin-Belegung am Wemos D1 Mini & Pegelwandler
Bauteil	Pin am Bauteil	Ziel-Pin	Hinweis / Besonderheit
1,3" OLED Display	VCC / GND	Wemos 3V3 / G	Stromversorgung (3,3V)
1,3" OLED Display	SCL / SDA	Wemos D1 / D2	I2C Takt- und Datenleitung
Drehgeber (KY-040)	+ / GND	Wemos 3V3 / G	Stromversorgung (3,3V)
Drehgeber (KY-040)	CLK / DT / SW	D6 / D7 / D3	Drehrichtung A/B und Tastendruck
Piezo-Buzzer	+ / -	Wemos D8 / G	PWM-Signal für Melodien & Jackpot-Sounds
Pegelwandler (LV)	LV / GND	Wemos 3V3 / G	Referenzspannung 3,3V
Pegelwandler (LV)	LV1 / LV2 / LV3	Wemos D5 / RX / TX	LV1 = Münzen, LV2 = Echo, LV3 = Servo (RX/TX nur bei USB-Upload abziehen)
Pegelwandler (HV)	HV / GND	5V / GND	Referenzspannung 5V
Münzprüfer	COIN (Weiß)	Pegelwandler HV1	Zusätzlich über 10 kOhm Widerstand an 5V (HV) (siehe Skizze unten)
Münzprüfer	+12V / GND	12V Netzteil (+) / (-)	GND zwingend mit Wemos G verbinden!
Ultraschall HC-SR04	VCC / GND	5V / G (GND)	Stromversorgung (5V)
Ultraschall HC-SR04	TRIG / ECHO	D0 / Pegelwandler HV2	Füllstandsmessung (distEmptyCm = 12)
SG90 Micro-Servo	Rot / Braun	5V / G (GND)	5V-Stromversorgung für Servo-Riegel
SG90 Micro-Servo	Orange (Signal)	Pegelwandler HV3	Entkoppeltes 5V-Steuersignal (garantiert sauberen Boot-Vorgang an TX)
WS2812B LED (1 Pixel)	DIN / 5V / GND	D4 / 5V / G	Fortschritts-LED rechts neben Display (Rot -> Grün, Gold-Blitz)

B. Skizze: Pullup-Widerstand am Münzprüfer (COIN)
Der 10 kOhm Pullup-Widerstand wird als Brücke zwischen dem weißen COIN-Kabel (HV1) und 5V (HV) eingelötet, damit das Signal im Ruhezustand sauber auf 5V liegt:

5V (HV) o----[ 10 kOhm ]----+----o COIN (Weiß vom Münzprüfer)
                            |
                            +----o Pegelwandler HV1  --->  LV1 an Wemos D5

C. Stromversorgung, Elko-Puffer & Schalterstellung am Münzprüfer
• Spannungsversorgung: Der Münzprüfer benötigt 12V DC. Der Wemos D1 Mini, der Pegelwandler (HV), der Ultraschallsensor, die WS2812B-LED und der SG90-Servo werden über den 12V-auf-5V Step-Down-Wandler versorgt. Alle GND-Leitungen müssen miteinander verbunden sein.
• Elko-Puffer am Step-Down-Wandler: Ein Elektrolyt-Kondensator (470 µF / 10V–16V) wird direkt parallel an den Ausgang des Step-Down-Wandlers gelötet (+ / langes Beinchen an OUT+ / 5V, - / weißer Streifen an OUT- / GND), um Anlaufstromspitzen des Servos abzufangen.
• Münzprüfer-Einstellung: Schiebeschalter oben auf NO (Normally Open), Schiebeschalter unten auf FAST (20 ms) oder MEDIUM (50 ms).
• Impulszuordnung (1 Impuls = 10 Cent): 10 ct = 1, 20 ct = 2, 50 ct = 5, 1 € = 10, 2 € = 20.

6. Münzprüfer (CH-926 / HX-916) auf Euro-Münzen programmieren
1. Halte ADD und MINUS ca. 2 Sekunden gedrückt, bis A erscheint, drücke kurz SET (E erscheint), stelle 5 Münzsorten ein und drücke SET.
2. Stelle nacheinander für alle 5 Münzsorten mit ADD/MINUS ein und bestätige jeden Wert mit SET:
   • Münze 1 (10 ct): H1 = 8, P1 = 1, F1 = 15
   • Münze 2 (20 ct): H2 = 8, P2 = 2, F2 = 15
   • Münze 3 (50 ct): H3 = 8, P3 = 5, F3 = 15
   • Münze 4 (1 €): H4 = 8, P4 = 10, F4 = 15
   • Münze 5 (2 €): H5 = 8, P5 = 20, F5 = 15
3. Halte SET ca. 2–3 Sekunden gedrückt, bis A1 erscheint, und wirf nacheinander jeweils 15 echte Münzen ein (A1 = 10 ct, A2 = 20 ct, A3 = 50 ct, A4 = 1 €, A5 = 2 €), bis das Display wieder auf 0 springt.
)rawliteral";