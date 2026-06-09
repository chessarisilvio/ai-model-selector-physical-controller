# AI Model Selector Physical Controller

## Descrizione
Controller fisico basato su ESP32 per selezionare modelli AI locali tramite encoder rotativo e pulsante, con feedback su display OLED e invio di comandi HID (tastiera/mouse) o tramite gateway OpenClaw.

## Architettura
- **ESP32**: microcontrollore principale
- **Display OLED SSD1306**: visualizza posizione selezionata e stato
- **Encoder rotativo**: seleziona indice modello
- **Pulsante encoder**: conferma selezione e invia comando
- **HID-Project**: emula tastiera e mouse per controllare il sistema host
- **Comunicazione OpenClaw (opzionale)**: invia dati via HTTP a gateway locale

## Installazione
1. Clonare il repository
2. Installare le dipendenze PlatformIO (librerie: Adafruit SSD1306, Adafruit GFX, RotaryEncoder, HID-Project)
3. Copiare `.env.example` in `.env` e configurare:
   - `ESP32_PORT`: porta seriale per il flashing
   - `MQTT_BROKER_URL` (opzionale)
   - `OPENCLAW_GATEWAY_URL` (opzionale)
4. Collegare l'hardware secondo lo schema in `hardware/BOM.md`

## Uso
1. Flashare il firmware sull'ESP32 con `platformio run --target upload`
2. Ruotare l'encoder per selezionare il modello desiderato (visualizzato sull'OLED)
3. Premere il pulsante dell'encoder per confermare:
   - Viene inviato un tasto 'a' tramite HID (da personalizzare)
   - Viene mostrato feedback sull'OLED
   - (Opzionale) viene inviata richiesta HTTP al gateway OpenClaw

## Esempi
- Vedere `src/main.cpp` per lo skeleton funzionante
- Personalizzare la sezione `// Stub: Send HID report` per inviare sequenze di tasti diverse
- Implementare `sendToOpenclaw()` per integrare con il proprio sistema di selezione modelli

## Stato
✅ COMPLETATO — 2026-06-10
- Struttura progetto creata
- Hardware definito e BOM redatto
- Firmware ESP32 skeleton implementato
- Guida build e flash manuale completata
- Documentazione aggiornata