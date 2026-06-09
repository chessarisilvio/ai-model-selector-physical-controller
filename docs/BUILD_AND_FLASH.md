# Guida Build e Flash — AI Model Selector Physical Controller

Compilare il firmware per ESP32, flashare il dispositivo e verificare il funzionamento HID.

## Prerequisiti

### Hardware

- Modulo ESP32 (WROOM o compatibile)
- Display OLED SSD1306 128×64 via I2C
- Encoder rotativo con pulsante (CLK, DT, SW)
- Cavo USB-A → Micro/USB-C (per dati e alimentazione)
- 4 pulsanti opzionali (BTN1–BTN4, non attivi nello skeleton)

### Software

- [Python 3.10+](https://www.python.org/downloads/)
- [Node.js 18+](https://nodejs.org/) (per PlatformIO CLI)
- Driver USB-Serial CH340/CP2102 (se necessario, dipende dal modulo ESP32)

## Installazione PlatformIO

```bash
npm install --global platformio
```

Verifica l'installazione:

```bash
pio --version
```

## Configurazione del progetto

Clona il repository e posiziona la directory di lavoro nella root del progetto:

```bash
cd ai-model-selector-physical-controller
```

### (Opzionale) Variabili d'ambiente

Se il firmware legge configurazioni da `.env`, copia il file di esempio:

```bash
cp .env.example .env
```

Modifica `.env` con i valori desiderati. Il file `.env` è ignorato da git.

## Compilazione

Dalla root del progetto:

```bash
pio run
```

Questo scarica le dipendenze (librerie Arduino, SSD1306, GFX, RotaryEncoder), compila il codice e genera il binario in `.pio/build/esp32dev/firmware.bin`.

Output atteso:

```
Processing esp32dev (platform: espressif32; board: esp32dev; framework: arduino)
--------------------------------------------------------------------------------
Verbose mode can be enabled via `-v, --verbose`
...
Checking .pio/build/esp32dev/firmware.bin
Retrieving maximum program size .pio/build/esp32dev/firmware.bin
...
========================= SUCCESS =========================
```

## Flash sul dispositivo

Collega l'ESP32 alla porta USB. Identifica la porta seriale:

**Linux:**
```bash
dmesg | tail -5
# Oppure
ls -l /dev/ttyUSB* /dev/ttyACM*
```

**macOS:**
```bash
ls /dev/cu.usbserial*
```

**Windows:**
- Controlla in Gestione Dispositivi → Porte (COM e LPT)

### Flash con un comando

PlatformIO gestisce automaticamente il flash dopo la compilazione:

```bash
pio run --target upload
```

Se la porta seriale non viene rilevata automaticamente, specificala:

```bash
pio run --target upload -e esp32dev --upload-port /dev/ttyUSB0
```

### Reset manuale

Dopo il flash, premi il pulsante **BOOT** sull'ESP32 (se presente) mentre premi e rilasci **RESET** per entrare in modalità download. In genere non è necessario con ESP32 moderni.

## Verifica della connessione seriale

Apri il monitor seriale per vedere i log di debug:

```bash
pio device monitor
```

Output atteso all'avvio:

```
I (0) CPU: I (0) ESP-IDF v...
...
System initialized
```

Premi `Ctrl+]` per uscire dal monitor seriale.

## Test del controller HID

### Encoder rotativo

Ruota l'encoder. Dovresti vedere sul monitor seriale:

```
Encoder position: 1
Encoder position: 2
Encoder position: -1
```

L'OLED dovrebbe aggiornare la posizione corrente.

### Pulsante encoder

Premi l'encoder (pressione sull'albero). Dovresti vedere:

```
Encoder button pressed
```

Il firmware invia un keystroke `A` come HID report. Verifica che il carattere appaia nel campo di testo attivo (browser, editor di testo, ecc.).

### Display OLED

All'avvio l'OLED mostra:

```
AI Model Selector
```

Dopo aver ruotato l'encoder:

```
AI Model Selector
Position: 3
```

Dopo aver premuto il pulsante:

```
AI Model Selector
Position: 3
Button pressed!
```

## Risoluzione problemi

### Il dispositivo non viene rilevato

1. Verifica il cavo USB (alcuni cavi sono solo per carica).
2. Prova una porta USB diversa.
3. Installa i driver USB-Serial (CH340, CP2102, o FTDI a seconda del modulo).
4. Su Linux, aggiungi l'utente al gruppo `dialout`:
   ```bash
   sudo usermod -a -G dialout $USER
   ```
   (richiede il riavvio del login)

### Flash fallisce con "Connection failed"

1. Tieni premuto il pulsante **BOOT** mentre premi **RESET**, poi rilascia BOOT.
2. Ripeti il flash.
3. Verifica di aver selezionato la porta corretta (`pio device list`).

### OLED non si accende

1. Verifica i collegamenti I2C: SDA → GPIO 21, SCL → GPIO 22.
2. Controlla l'alimentazione VCC (3.3V).
3. L'indirizzo I2C predefinito è `0x3C`. Se il tuo display usa `0x3D`, modifica il codice:
   ```cpp
   display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
   ```

### Encoder non risponde

1. Verifica i collegamenti: CLK → GPIO 18, DT → GPIO 19, SW → GPIO 23.
2. Controlla che l'encoder abbia una massa comune con l'ESP32.
3. Il pulsante SW usa `INPUT_PULLUP` — non serve resistenza esterna.

### Il keystroke HID non arriva al computer

1. Assicurati che la finestra attiva sia un campo di testo.
2. Alcuni browser/app bloccano input da dispositivi HID non riconosciuti.
3. Prova con un editor di testo locale (VS Code, gedit, ecc.) per il test.

## Note sui test di performance GPU

I test di performance GPU (switch modello, latenza, throughput) richiedono che le GPU del sistema host siano libere da altri carichi di lavoro. Esegui i test di integrazione solo quando:

- Nessuna inferenza AI è in esecuzione su RTX 3050 o Tesla P40
- Il sistema non sta eseguendo benchmark o training in parallelo
- Le temperature GPU sono sotto la soglia di throttle

## Prossimi passi

Vedi `TASK.md` per la panoramica completa del progetto e le fasi successive.
