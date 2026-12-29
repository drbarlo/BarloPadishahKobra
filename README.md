# Dr. Barlo Padishah Cobra v1.0 (Windows 64-bit VST3)

Kabinsiz (Amp Head - Barlo Reactive 212 v1.1 veya harici IR'lar icin tasarlanmis), sifir global NFB'li, tamamen beyaz-kutu algoritmik **Matchless / AC15 / AC20 / Maz 18** ruhunda butik amiral gemisi VST3 eklentisi.

## Ozellikler
- **3 Secmeli V1 Preamfi Lambasi (`EF86 / 5879 / 12AX7 //`) + `HI / LO (-6 dB)` Giris:**
  - `EF86`: Klasik Ingiliz pentod pariltisi ve yogun harmonik patlama.
  - `5879`: Daha yagli, alt-ortasi dolgun Amerikan pentod dokusu.
  - `12AX7 //`: Paralel cift triyot — daha siki bas, yuksek headroom ve keskin nota ayrimi.
- **3 Konumlu Katot Bypass (`0.68 uF / 2.2 uF / 22 uF`) + 6 Konumlu Matchless Kuplaj Rotary (`1..6`):**
  - Katot bypass kirilmadan ONCE bas/mid kazancini sekillendirir; 6'li Rotary plaka cikisinda 480 Hz -> 28 Hz arasi ince pariltidan kalin govdeye tarar.
- **3 Preamp Yonlendirmesi (`SINGLE / PARALLEL / CASCADE`):**
  - `SINGLE`: Safkan tek kat (`V1a` + 6'li Rotary + `VOL 1`).
  - `PARALLEL`: %100 ayni fazda Plexi *jumped* paralel mimari (`V1a Rotary + VOL 1` || `V1b Ayni Lamba + 230 Hz Bass Cut + VOL 2`).
  - `CASCADE`: Hot-rod seri kaskat (`V1a Rotary + VOL 1` -> `155 Hz Anti-Flub Bass Cut` -> **Sicak `12AX7` 2. Kat** -> `VOL 2`).
- **Sifir Bogmali `BASS / MIDDLE / TREBLE` + Tek Tik `EQ BYPASS` + Pre-PI `MASTER` + Gercek Diferansiyel `CUT`**
- **3 Secmeli Sifir-NFB Faz Cevirici (`LTP / CATHODYNE / PARAPHASE`):**
  - Temiz seviyede 0.1 dB hassasiyetle eslenmis; yuklenince `LTP` (siki/hizli), `CATHODYNE` (5E3 esnek/asimetrik) ve `PARAPHASE` (1958 AC15 / GA-40 odunsu 2. harmonik) karakterlerini aninda degistirir.
- **4 Modlu Katot Bias Guc Kati + Gercek Statik/Dinamik B+ Merdiveni + `400V / 450V` Tap (`5881 / EL34`):**
  - `18W 2xEL84` (`345V SS / ~307V EZ81`, `RS OT`), `30W 4xEL84` (`355V SS / ~334V GZ34`, `Matchless OT`), `30W 2x5881` & `36W 2xEL34` (`ClassicTone Plexi OT`, secilebilir `400V / 450V` B+ Tap + `GZ34 / SS`).
- **Studyo Kati:** `OS: 2x / 4x / 8x` + `AUTO 8x MIXDOWN`, `7-Bant Gyrator GE-7 (PRE/POST/OFF)` ve `666 Hz Cift Shelf (PRE/POST/OFF)`.
