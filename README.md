

---

# 🚀 Getting Started

## Prerequisites

Before building the project, ensure you have the following installed:

* Visual Studio Code
* PlatformIO Extension *(or Arduino IDE)*
* Two ESP32 Development Boards
* USB Cables
* MPU6050 Accelerometer
* MAX30102 Pulse Oximeter Sensor
* SSD1306 OLED Display
* Microphone Module
* Vibration Motor with Driver
* Buzzer
* Push Button

> **Note:**
> The original project used an **Edge Impulse TinyML model** for baby cry classification. Since the generated deployment files are not included in this repository, the published version uses a **microphone amplitude threshold-based classifier**.

---

# 📥 Installation

1. Clone the repository.

```bash
git clone https://github.com/yourusername/MOM-LINK.git
```

2. Open the project using **Visual Studio Code** with **PlatformIO**, or use **Arduino IDE**.

3. Install the required libraries:

* Wire
* WiFi
* ESP-NOW
* Adafruit GFX
* Adafruit SSD1306
* MAX30105

4. Update the Baby Unit firmware with the MAC address of the Mother Unit.

```cpp
uint8_t motherAddress[] = {
    0x24,0x6F,0x28,0xAB,0xCD,0xEF
};
```

5. Upload the **Baby Unit** firmware to one ESP32.

6. Upload the **Mother Unit** firmware to the second ESP32.

7. Power both ESP32 boards.

---

# ▶️ Usage

### Baby Unit

1. Power the Baby Unit ESP32.
2. The MPU6050 continuously detects whether the baby is present on the mattress.
3. The microphone continuously monitors surrounding sounds.
4. Sound is classified as:

   * Cry
   * Hungry
   * Noise
5. The Baby Unit packages the occupancy status and sound classification.
6. The information is transmitted wirelessly to the Mother Unit using ESP-NOW every second.

---

### Mother Unit

1. Power the Mother Unit ESP32.
2. The OLED display continuously shows:

   * Mother's status
   * Current sound classification
   * Alert status
3. Incoming sound classifications are buffered.
4. Majority voting over the recent predictions reduces false alarms.
5. If the baby is detected on the mattress and the sound is classified as **Cry** or **Hungry**, the alert sequence begins.

The alert sequence consists of:

* **Level 1:** Low vibration
* **Level 2:** Medium vibration
* **Level 3:** High vibration
* **Final Stage:** Buzzer activation

6. When the mother places a finger on the MAX30102 sensor for approximately **2 seconds**, the system detects that she is awake and immediately stops all active alerts.

7. A push button is also provided for manual alert testing.

---

# 📁 Repository Structure

```text
MOM-LINK/
│
├── Baby_Unit.ino          # Baby monitoring firmware
├── Mother_Unit.ino        # Mother alert system firmware
└── README.md              # Project documentation
```

> **Note:** Only the files explicitly available in this conversation are included.

---

# 🧠 TinyML Information

The original implementation of this project used **Edge Impulse TinyML** for baby cry classification.

The TinyML model and generated deployment files were not available when preparing this repository.

To keep the project functional and compilable, the published version replaces the TinyML classifier with a **microphone amplitude threshold-based classifier**.

The project architecture remains compatible with future integration of the original TinyML model.

---

# 🔗 Project Showcase

This project was developed as a hardware-based IoT solution for maternal–infant safety monitoring.

> **https://www.linkedin.com/posts/abu-sufiyan-k-3419a1328_idcnexus-hackathonexperience-iot-activity-7428067985229000704-XuPX?utm_source=share&utm_medium=member_desktop&rcm=ACoAAFK6XqEB5FC1LAbWbZURtxTmLcfmIWD-DSo**

---

# 🔮 Future Improvements

The following are **suggestions** and are **not implemented** in the current repository:

* Restore the original Edge Impulse TinyML cry classification model
* Mobile application integration
* Cloud-based event logging
* Push notifications for caregivers
* Battery level monitoring
* Data analytics for infant activity
* Support for additional infant health sensors
* Remote monitoring through Wi-Fi or MQTT

---

# 📄 License

This project is licensed under the **MIT License**.

The MIT License is recommended because it allows others to use, modify, and distribute the project while giving proper credit to the original author.

---

# 👨‍💻 Author

**Abu Sufiyan K**

**Electronics and Communication Engineering (ECE) Student**

### Connect with Me

* **GitHub:** [https://github.com/kabusufiyan2006](https://github.com/kabusufiyan2006)
* **LinkedIn:** [https://www.linkedin.com/in/abu-sufiyan-k-3419a1328](https://www.linkedin.com/in/abu-sufiyan-k-3419a1328)

---

## ⭐ Support

If you found this project helpful, consider giving this repository a **⭐ Star** on GitHub. Your support is greatly appreciated!
