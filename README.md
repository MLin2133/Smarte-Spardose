# 🐷 Smarte Spardose Pro (ESP8266)

Eine autarke, smarte Spardose für den **ESP8266** (Wemos D1 Mini), die eingeworfene Euro-Münzen über einen **programmierbaren elektronischen Münzprüfer** sowie Geldscheine über ein **Web-Dashboard** erfasst, dauerhaft im **EEPROM** speichert, auf einem **1,3" SH1106 OLED-Display** darstellt, per **Drehencoder (KY-040)** bedient wird, die Schublade per **SG90-Servo & PIN-Code** verriegelt und Push-Benachrichtigungen (**ntfy**) versendet.

---

## ✨ Features

* **3 Spar-Töpfe (Unterkonten) mit Auto-Split, Fokus-Modus & Umbuchung:** Verwalte drei frei benennbare Sparziele (z. B. *Hauptziel*, *Technik & Hobby*, *Notgroschen*) mit eigenem Fortschrittsbalken, **direkter Umbuchungs-Funktion zwischen den Töpfen** (inkl. Historien- & CSV-Protokoll) und eigener Push-Benachrichtigung bei Zielerreichung – wahlweise mit **100 % Fokus-Zuweisung** (per Klick am Web-Dashboard oder OLED umschaltbar) oder **prozentualer Auto-Aufteilung** (z. B. `50 % / 30 % / 20 %`).
* **Live-Kontostand, Sparziel-Prognose & Daily Streak:** Berechnung der täglichen Sparrate (`Ø €/Tag`), des voraussichtlichen Zieldatums, der Spar-Serie in Tagen sowie automatische Meilenstein-Feiern (`10 €` bis `500 €`) und Jackpot-Melodien bei 2-Euro-Münzen.
* **Monats-Sparziel & 6-Monats-Balkendiagramm:** Überwacht dein monatliches Sparziel (Standard: `50,00 €`) mit eigenem Fortschrittsbalken und stellt die eingezahlten Beträge der letzten 6 Monate übersichtlich als Diagramm dar.
* **Münz- & Schein-Zählung sowie Wechselgeld-Rechner:** Automatische Erkennung von `10 ct` bis `2 €` per Münzprüfer, 1-Klick-Erfassung von `5 €` bis `50 €` Scheinen sowie passwortgeschützter Wechselgeld-Rechner mit gezielter oder anteiliger Entnahme (`-€`) aus den Töpfen.
* **Ultraschall-Füllstandsüberwachung & steuerbare Fortschritts-LED:** Misst den Füllstand der Münzschublade (`HC-SR04`) inklusive Voll-Warnung ab `90 %` sowie optischer Statusanzeige über eine `WS2812B`-RGB-LED (im Web-Dashboard dauerhaft schaltbar, wahlweise für **Gesamtziel** oder **Aktiven Topf**, inklusive Regenbogen-Farbtest).
* **Smart-Lock mit PIN-Code & Notentriegelung:** Elektronische Schubladen-Verriegelung per `SG90`-Servo – Öffnung wahlweise über 4-stelligen PIN-Code am Gerät oder per Klick im Web-Dashboard für 10 Sekunden (inkl. mechanischer Notentriegelung von außen bei Stromausfall).
* **8 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern durch Guthaben, Statistik, 3 Spar-Töpfe, Töne, PIN-geschütztes Leeren, WLAN-Info, PIN-Entriegelung und interaktives Spar-Spiel (*Daily Quest*).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Zugangsdaten, Passwörter, Spar-Töpfe und PIN werden bequem über einen Einrichtungs-Assistenten im Browser (`http://spardose.local`) konfiguriert und lassen sich komplett als JSON-Backup (`spardose_pro_backup.json`) sichern/wiederherstellen.
* **Komfortable Verwaltung, integrierte Anleitung & OTA-Updates:** Passwortgeschützte Einstellungen inkl. **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart**, **CSV-Export** (`spardose_historie.csv`), direkt im Browser abrufbarer Bedienungsanleitung (`http://spardose.local`) sowie kabellosem **Browser-Firmware-Update (`.bin`-Upload)** und **ArduinoOTA**.

---

## 🛠️ Benötigte Hardware, Schaltplan & Bibliotheken

### Hardware
* **Wemos D1 Mini (ESP8266, 4 MB Flash)**
* **Programmierbarer elektronischer Münzprüfer** (z. B. CH-926 / HX-916, 12V DC, mit `10 kΩ` Pullup-Widerstand)
* **4-Kanal Logikpegelwandler (3,3V ↔ 5V)**
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Ultraschallsensor HC-SR04**
* **SG90 Micro-Servo**
* **Piezo-Buzzer (passiv) & 1× WS2812B RGB-LED**
* **12V DC Netzteil + 12V-auf-5V Step-Down-Wandler** (inkl. **`470 µF / 10V–16V`** Elektrolytkondensator am 5V-Ausgang zum Abfangen der Servo-Stromspitzen)

### Pin-Belegung (Wemos D1 Mini & Pegelwandler)

| Bauteil | Pin am Bauteil | Ziel-Pin | Hinweis / Besonderheit |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | VCC / GND | Wemos `3V3` / `G` | Stromversorgung (3,3V) |
| **1,3" OLED (SH1106)** | SCL / SDA | Wemos `D1` / `D2` | I2C Takt- und Datenleitung |
| **KY-040 Encoder** | `+` / GND | Wemos `3V3` / `G` | Stromversorgung (3,3V) |
| **KY-040 Encoder** | CLK / DT / SW | `D6` / `D7` / `D3` | Drehgeber & Taster |
| **Piezo-Buzzer** | `+` / `-` | Wemos `D8` / `G` | PWM-Signal für Melodien & Jackpot-Sounds |
| **Pegelwandler (LV)** | LV / GND | Wemos `3V3` / `G` | Referenzspannung 3,3V |
| **Pegelwandler (LV)** | LV1 / LV2 / LV3 | Wemos `D5` / `RX` / `TX` | `RX`/`TX` bei USB-Upload kurz abziehen |
| **Pegelwandler (HV)** | HV / GND | `5V` / `GND` | Referenzspannung 5V |
| **Münzprüfer** | COIN (Weiß) | Pegelwandler `HV1` | Zusätzlich über `10 kΩ` Pullup an `5V (HV)` |
| **Münzprüfer** | `+12V` / GND | 12V Netzteil (`+`) / (`-`) | `GND` zwingend mit Wemos `G` verbinden |
| **Ultraschall HC-SR04** | TRIG / ECHO | `D0` / Pegelwandler `HV2` | 5V-Versorgung (`distEmptyCm = 12`) |
| **SG90 Micro-Servo** | Signal (Orange) | Pegelwandler `HV3` | 5V-Versorgung; entkoppeltes Signal an `TX` |
| **WS2812B LED** | DIN / 5V / GND | `D4` / `5V` / `G` | Fortschritts-LED rechts neben dem Display |

![Anschlussplan Smarte Spardose Pro](Anschlussplan.svg)


### Münzprüfer (`CH-926` / `HX-916`) auf Euro-Münzen programmieren
* **Schalterstellung:** Oberer Schiebeschalter auf **`NO`** (*Normally Open*), unterer Schiebeschalter auf **`FAST` (20 ms)** oder **`MEDIUM` (50 ms)**.
* **Anlern-Ablauf (1 Impuls = 10 Cent):**
  1. Halte `ADD` und `MINUS` ca. 2 Sekunden gedrückt, bis `A` erscheint, drücke kurz `SET` (`E` erscheint), stelle **`5`** Münzsorten ein und drücke `SET`.
  2. Stelle nacheinander für alle 5 Sorten mit `ADD`/`MINUS` ein und bestätige jeden Wert mit `SET`:
     * **Münze 1 (`10 ct`):** `H1 = 8`, `P1 = 1`, `F1 = 15`
     * **Münze 2 (`20 ct`):** `H2 = 8`, `P2 = 2`, `F2 = 15`
     * **Münze 3 (`50 ct`):** `H3 = 8`, `P3 = 5`, `F3 = 15`
     * **Münze 4 (`1 €`):** `H4 = 8`, `P4 = 10`, `F4 = 15`
     * **Münze 5 (`2 €`):** `H5 = 8`, `P5 = 20`, `F5 = 15`
  3. Halte `SET` ca. 2–3 Sekunden gedrückt, bis `A1` erscheint, und wirf nacheinander jeweils **15 echte Münzen** ein (`A1` = 10 ct, `A2` = 20 ct, `A3` = 50 ct, `A4` = 1 €, `A5` = 2 €), bis das Display wieder auf `0` springt.

### Arduino-Bibliotheken
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `Adafruit NeoPixel` (by Adafruit)
* `ArduinoJson` (Version 7.x)

---

## 🚀 Installation

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** (https://github.com/MLin2133/Smart-Pro-Flasher/raw/main/firmware/spardose.bin)

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`Spardose-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://Spardose.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.

---

## 🚀 Ersteinrichtung

1. Verbinde dich nach dem Start mit dem offenen WLAN **`Spardose-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://spardose.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten** (Admin-/OTA-Passwort, Sparziel, Schubladen-PIN `0001–9999`, optional Startbetrag & `ntfy`-Kanal).

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Bootscreen & Standby:** Beim Start zeigt das Display für 5 Sekunden einen zufälligen Startbildschirm (*Sparschwein*, *Tresor* oder *Maker-Zahnrad*). Nach 30 Sekunden Inaktivität schaltet sich das Display automatisch ab – ein Dreh oder Klick weckt es sofort wieder auf.
* **Navigation:** Durch **Drehen** wechselst du durch die 8 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **GUTHABEN / VOLL!** | Zeigt den aktuellen Gesamtbetrag in Euro, den Fortschrittsbalken sowie das Sparziel in Prozent (ab `90 %` Schubladen-Füllstand erscheint `VOLL!`). |
| **2** | **STATISTIK** | Zeigt oben die Stückzahlen der eingeworfenen Münzen (`2E`, `1E`, `50ct`, `20ct`, `10ct`) und unten die Stückzahlen der verbuchten Geldscheine (`5E`–`50E`). |
| **3** | **SPARZIEL** | Zeigt den aktiven Spar-Topf samt eigenem Fortschrittsbalken (bzw. alle 3 Töpfe im Auto-Split-Modus). **Klick:** Wechselt direkt zum nächsten aktiven Topf und aktualisiert die Status-LED. |
| **4** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **5** | **LEEREN** | **Klick:** Öffnet die Sicherheitsabfrage (*„Wirklich löschen?“*) mit anschließender 4-stelliger **PIN-Abfrage**, um Guthaben, Statistik, Serie und Historie auf `0,00 €` zurückzusetzen. |
| **6** | **WLAN-INFO** | Zeigt `http://spardose.local`, die IP-Adresse, die WLAN-Signalstärke (`dBm`) samt Balkensymbol sowie ein Smartphone-Symbol bei aktiver Browser-Verbindung. |
| **7** | **ENTRIEGELN** | **Klick:** Startet die 4-stellige **PIN-Eingabe**. Bei richtiger PIN öffnet der SG90-Servo die Münzschublade für 10 Sekunden und sendet eine Push-Mitteilung. |
| **8** | **QUEST** | Zeigt eine zufällige Tages-Sparaufgabe. **Klick:** Würfelt eine neue Sparaufgabe. |

### Im Web-Dashboard (`http://spardose.local`)
* **Guthaben, Prognose, Streak & Schubladen-Füllstand:** Live-Kontostand, Gesamt-Fortschrittsbalken, Schubladen-Füllstand in Prozent (inkl. Warnbanner ab `90 %`), automatische Sparziel-Prognose (`Ø €/Tag` & Zieldatum) sowie deine aktuelle Spar-Serie (*Daily Streak*).
* **Monats-Sparziel & 6-Monats-Trend:** Fortschrittsbalken für dein monatliches Sparziel sowie ein 6-Monats-Balkendiagramm der monatlichen Einzahlungen.
* **Spar-Töpfe (Unterkonten):** Live-Fortschritt aller 3 Töpfe mit 1-Klick-Auswahl des aktiven Topfes.
* **Münz-Übersicht, Schein-Einwurf & Historie:** Stückzahlen aller Münzen und Scheine, Schnell-Buttons (`+ 5 €`, `+ 10 €`, `+ 20 €`, `+ 50 €`), Historie der letzten 10 Buchungen sowie CSV-/Excel-Export (`spardose_historie.csv`).
* **Einstellungen (Passwortgeschützt):**
  * **Kontostand & Monatsziel:** Startbetrag manuell setzen, Monats-Sparziel anpassen oder 6-Monats-Trend zurücksetzen.
  * **Spar-Töpfe & Umbuchung:** Namen, Zielbeträge und Prozentanteile der 3 Töpfe konfigurieren (`Fokus-Modus` vs. `Split-Modus`) sowie Guthaben zwischen den Töpfen umbuchen.
  * **Wechselgeld-Rechner & Entnahme:** Berechnet die Netto-Einzahlung bei Scheinwechsel und verbucht Entnahmen gezielt aus einem Topf oder anteilig aus allen Töpfen.
  * **Benachrichtigungen, PIN & Zeit:** Schubladen-PIN (`0001–9999`), `ntfy`-Kanal & -Server, Nachtruhe-Zeiten (Standard: `22–7 Uhr`) und NTP-Zeitserver anpassen.
  * **Bedienung, LED & Schublade:** Ton, Nachtruhe, `ntfy`-Push, Status-LED (`AN`/`AUS` sowie Modus `Gesamtziel` vs. `Aktiver Topf`), Test-Ton, Regenbogen-LED-Test, OLED aufwecken und Schublade öffnen (`10s`).
  * **Wartung, Anleitung & Backup:** JSON-Backup speichern (`spardose_pro_backup.json`) & wiederherstellen, Passwort ändern, Spardose leeren, WLAN zurücksetzen, Werkseinstellungen, ESP-Neustart, direktes `.bin`-Firmware-Update sowie vollständige Bedienungsanleitung im Browser (`http://spardose.local`).

*(Mechanische Notentriegelung bei Stromausfall: Rechts hinten unten an der Gehäuseaußenseite durch das `2,5-mm`-Loch das Servo-Ruderhorn mit einer Büroklammer nach vorne schieben.)*

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard:** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`spardose @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Spardose-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Unterstützung

* Alle Zugangsdaten (WLAN, Admin-Passwort, PIN-Code, `ntfy`-Kanal) sowie dein Kontostand, deine Spar-Töpfe und Buchungen werden ausschließlich lokal im **EEPROM** deines ESP8266 gespeichert.
* Über den Button **„Einstellungen sichern“** kannst du deine gesamte Konfiguration jederzeit als `spardose_pro_backup.json` sichern und bei Bedarf wiederherstellen.

---

## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee oder etwas Filament unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## 🖨️ 3D-Druck-Gehäuse (OpenSCAD)

Für die **Smarte Spardose Pro** steht ein mehrteiliges, passgenaues **3D-Druck-Gehäuse** (`175 × 155 × 215 mm`, `3,0 mm` Wandstärke, `6,0 mm` Außenkanten-Rundung) in **OpenSCAD** zur Verfügung *(stelle sicher, dass **`martin_logo.svg`** beim Rendern im selben Ordner liegt)*:

* **Hauptgehäuse (`spardose_hauptgehaeuse.scad`):**
  * **Linke Kammer (Fallschacht):** Frontausschnitt (`48 × 105 mm`) samt `M4`-Verstärkungsbuchsen für den elektronischen Münzprüfer (`CH-926` / `HX-916`), daneben ein senkrechter **Geldschein-Einwurfschlitz** (`3,2 × 72 mm`), darunter komplett offen zur Schublade sowie eine auf `135 mm` Höhe angebrachte Einschubhalterung für den **HC-SR04 Ultraschallsensor**.
  * **Rechte Kammer (Elektronikfach):** Getrenntes Elektronikfach oberhalb der Schublade (`z = 78 mm`) mit Sichtfenster (`30,5 × 16,5 mm`) und `M2.5`-Schraubdomen für das **1,3" OLED-Display**, `5,2-mm`-Bohrung für die **WS2812B-Status-LED**, `7,2-mm`-Bohrung für den **KY-040 Drehencoder**, Haltering + `3-mm`-Schallöffnung für den **12-mm-Piezo-Buzzer**, Einsteck-Ausschnitt (`12,6 × 23,2 mm`) im Zwischenboden für den stehenden **SG90-Servo** sowie einer versteckten `2,5-mm`-Notentriegelungsbohrung an der rechten Außenseite.
* **Große Münzschublade (`spardose_schublade.scad`):**
  * Passgenaue Schublade (`167 × 147 × 68 mm`) über die gesamte Gehäusebreite mit glatt bündiger Frontplatte, mittigem Griff (`30 × 10 × 10 mm`), geprägtem Front-Logo (`martin_logo.svg`, `0,8 mm` Tiefe) und einer **Verriegelungstasche** innen rechts, in die das waagerechte Ruderhorn des SG90-Servos eingreift.
* **Zweiteilige Rückwand (`spardose_rueckwand.scad`):**
  * Wird jeweils einmal mit `seite = "links"` und einmal mit `seite = "rechts"` gerendert (`87,5 × 137 mm`), schließt das obere Elektronik- und Münzprüferfach mit `8× M3`-Schrauben ab und verfügt über Lüftungsschlitze oben, eine `12-mm`-Kabeldurchführung unten sowie ein zentriertes Rückseiten-Logo (`martin_logo.svg`).
* **Druckempfehlung:**
  * **Material:** **PLA+** oder **PETG**
  * **Einstellungen:** `0,20 mm` Schichthöhe, `15–20 %` Infill, `3` Wandlinien – alle Teile sind für den liegenden Druck optimiert (für die kleine Verriegelungstasche innen in der Schublade empfiehlt sich ein punktueller Support).

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Achte beim Anschluss des `12V DC`-Netzteils, des Step-Down-Wandlers und der Pegelwandler auf korrekte Polung und saubere Isolierung aller Leitungen.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten oder Wertsachen übernommen.
