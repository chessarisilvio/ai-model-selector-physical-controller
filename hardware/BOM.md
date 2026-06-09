# Bill of Materials (BOM) for AI Model Selector Physical Controller

## Components

| Component | Description | Quantity | Notes |
|-----------|-------------|----------|-------|
| ESP32 | ESP32 DevKitC or similar (e.g., ESP32-WROOM-32) | 1 | Main microcontroller |
| Rotary Encoder | Incremental rotary encoder with push button (e.g., EC11) | 1 | For navigation and selection |
| OLED Display | 128x64 pixels, I2C interface, SSD1306 driver | 1 | For visual feedback |
| Push Buttons (Optional) | Normally open, momentary push buttons | 2-4 | For additional functions (e.g., model presets) |
| Jumper Wires | Male-to-male, various lengths | ~20 | For prototyping on breadboard |
| Breadboard | Standard 400-point breadboard | 1 | For prototyping (optional for final build) |
| Perfboard or PCB | For final soldered version | 1 | Optional, for permanent assembly |
| Connectors | Pin headers, screw terminals, or wire-to-board connectors | As needed | For connecting wires to ESP32 and peripherals |
| Resistors | 10kΩ pull-up resistors (if not using internal pull-ups) | 2-4 | For rotary encoder and buttons |
| Capacitors | 0.1µF decoupling capacitors (optional) | 1-2 | For power stability |

## Wiring Diagram

### ESP32 Pinout Connections

| ESP32 GPIO | Function | Connected To | Notes |
|------------|----------|--------------|-------|
| GPIO21 | I2C SDA | OLED SDA | Can be changed via software |
| GPIO22 | I2C SCL | OLED SCL | Can be changed via software |
| GPIO18 | Rotary Encoder CLK | Encoder CLK | |
| GPIO19 | Rotary Encoder DT | Encoder DT | |
| GPIO23 | Rotary Encoder SW | Encoder SW (push button) | Uses internal pull-up |
| GPIO25 | Optional Button 1 | One side of button | Other side to GND |
| GPIO26 | Optional Button 2 | One side of button | Other side to GND |
| GPIO27 | Optional Button 3 | One side of button | Other side to GND |
| GPIO14 | Optional Button 4 | One side of button | Other side to GND |
| 3.3V | Power | OLED VCC, Encoder VCC | |
| GND | Ground | OLED GND, Encoder GND, Button GNDs | |

### Text-Based Wiring Description

1. **OLED Display (SSD1306)**:
   - Connect VCC to 3.3V on ESP32
   - Connect GND to GND on ESP32
   - Connect SDA to GPIO21 (I2C SDA)
   - Connect SCL to GPIO22 (I2C SCL)

2. **Rotary Encoder**:
   - Connect CLK to GPIO18
   - Connect DT to GPIO19
   - Connect SW to GPIO23 (with internal pull-up enabled in code)
   - Connect VCC to 3.3V
   - Connect GND to GND

3. **Optional Push Buttons** (if used):
   - Connect one side of each button to a GPIO (e.g., GPIO25, GPIO26, GPIO27, GPIO14)
   - Connect the other side of each button to GND
   - Enable internal pull-up resistors in code for these GPIOs

### Mermaid Diagram (for GitHub rendering)

```mermaid
flowchart LR
    subgraph ESP32
        direction TB
        VCC[3.3V] -->|Power| OLED_VCC[OLED VCC]
        VCC -->|Power| ENC_VCC[Encoder VCC]
        GND[GND] -->|Ground| OLED_GND[OLED GND]
        GND -->|Ground| ENC_GND[Encoder GND]
        GND -->|Ground| BTN_GND[Button GNDs]
        SDA[GPIO21] -->|I2C SDA| OLED_SDA[OLED SDA]
        SCL[GPIO22] -->|I2C SCL| OLED_SCL[OLED SCL]
        CLK[GPIO18] -->|Encoder CLK| ENC_CLK[Encoder CLK]
        DT[GPIO19] -->|Encoder DT| ENC_DT[Encoder DT]
        SW[GPIO23] -->|Encoder SW| ENC_SW[Encoder SW]
        BTN1[GPIO25] -->|Button 1| BTN1_PIN[Button 1]
        BTN2[GPIO26] -->|Button 2| BTN2_PIN[Button 2]
        BTN3[GPIO27] -->|Button 3| BTN3_PIN[Button 3]
        BTN4[GPIO14] -->|Button 4| BTN4_PIN[Button 4]
    end

    subgraph OLED[OLED Display 128x64]
        OLED_VCC
        OLED_GND
        OLED_SDA
        OLED_SCL
    end

    subgraph Encoder[Rotary Encoder]
        ENC_VCC
        ENC_GND
        ENC_CLK
        ENC_DT
        ENC_SW
    end

    subgraph Buttons[Optional Push Buttons]
        BTN1_PIN
        BTN2_PIN
        BTN3_PIN
        BTN4_PIN
        BTN_GND
    end
```

## Notes

- All components operate at 3.3V logic level. Ensure compatibility.
- For the rotary encoder, software debouncing is recommended.
- The OLED display uses I2C communication at 400kHz (standard mode).
- Internal pull-up resistors on ESP32 GPIOs can be used for the encoder SW and optional buttons to reduce external components.
- When moving to a permanent build, consider using a perfboard or custom PCB with appropriate connectors.
- Cable lengths should be kept short to minimize noise, especially for I2C lines.