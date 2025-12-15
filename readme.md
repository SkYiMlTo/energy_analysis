# Energy Consumption Analysis of ESP8266 Under Different Network Conditions

## 1. Project Objectives

The objective of this project is to analyze and compare the electrical current consumption of an ESP8266 microcontroller under various operating and network conditions.

More specifically, the goals are to:

* Measure **current consumption** over time for different ESP8266 behaviors
* Quantify:

  * Total charge consumption (Coulombs)
  * Average current (Amperes)
  * Peak current (Amperes)
* Understand the impact of Wi‑Fi, MQTT communication, and network stress on energy usage
* Provide reproducible experiments and clear visualizations to support conclusions

This work is useful for:

* Embedded system power optimization
* IoT device battery-life estimation
* Understanding the energy cost of network communication

---

## 2. Experimental Setup

### 2.1 Hardware Setup

* **Microcontroller**: ESP8266
* **Current Measurement**: External measurement circuit (ACS712) connected to the ESP8266 power supply
* **Network**: Wi‑Fi connection to local MQTT broker

### 2.2 MQTT Broker

* **Broker**: Mosquitto
* **Host**: Raspberry Pi
* **Deployment**: Docker container

The Raspberry Pi acts as a local MQTT broker to which the ESP8266 connects. This setup allows controlled experimentation without relying on external cloud services.

---

### 2.3 Command Sender

* **Machine**: macOS laptop
* **Language**: Python
* **Link**: [Script](experimentation_codes/mac_python_in_terminal_led_toggle_script_mqtt.py)
* **Role**:

  * Send MQTT messages
  * Trigger LED blinking
  * Generate high-frequency message traffic (stress tests)

This component simulates user commands or external services interacting with the ESP8266.

---

### 2.4 Global Architecture

The global workflow is:

1. Python script sends commands via MQTT
2. Mosquitto broker relays messages
3. ESP8266 reacts (LED on/off, blinking, etc.)
4. Current consumption is measured and logged

![MQTT Broker Setup](img/diagram.jpeg)
![System Architecture](img/setup.jpeg)

---

## 3. Dataset Description

Each experiment produces a CSV file with the following structure:

```csv
time_s,current_A
5.00,-0.12
5.10,0.02
...
```

* `time_s`: time in seconds
* `current_A`: measured current in Amperes

All datasets are stored in:

```
energy_analysis/dataset/
```
* **Link**: [Dataset](dataset/)
---

## 4. Experimentations

A global comparison was performed in order to evaluate and contrast the electrical behavior of the ESP8266 across all experimental scenarios using a common scale. This comparison makes it possible to directly observe how different operating conditions impact current consumption, both in magnitude and variability, and to relate instantaneous behavior to overall energy usage.

The absolute current over time provides insight into the total electrical activity of the system regardless of current direction. This representation is particularly useful for understanding the overall stress imposed on the power supply and for comparing how sustained or burst-like different workloads are. In contrast, the signed current plot preserves the direction of current flow and highlights transient behaviors, oscillations, and potential regenerative effects that are hidden when only absolute values are considered.

This section presents the different experiments conducted on the ESP8266. For each experiment, two plots are provided:

- **Signed current plot**: shows the real current flow, including positive and negative values
- **Absolute current plot**: shows the magnitude of current consumption, ignoring direction

All plots are generated automatically by the data exploitation scripts and stored in the `plots/` directory.


Important note: In the dataset, there are 10 measurements per second (0.1s interval between samples). For the plots, this information is too much to be visualized on the plot. Therefore, during the plotting phase, the data is down sampled to 1 measurement per 10 seconds (10s interval between samples) to enhance readability.


---

### 4.1 Consumption – LED Off

**Description**:
- ESP8266 powered on
- Wi-Fi enabled
- LED permanently off

**Purpose**:
- Establish a baseline consumption
- Measure idle current draw of the ESP8266

**Plots**:

- Signed current:
  ![LED Off Signed Current](plots/signed_current/led_off_signed_current.png)

- Absolute current:

  ![LED Off Absolute Current](plots/total_current/led_off_absolute_current.png)

---

### 4.2 Consumption – LED On

**Description**:
- ESP8266 powered on
- LED permanently on

**Purpose**:
- Measure additional consumption caused by the LED

**Observations**:
- Slight increase in average current compared to LED off
- LED contribution remains small compared to Wi-Fi usage (described after)

**Plots**:

- Signed current:
  ![LED On Signed Current](plots/signed_current/led_on_signed_current.png)
- Absolute current:
  ![LED On Absolute Current](plots/total_current/led_on_absolute_current.png)

---

### 4.3 Consumption – MQTT Connected (Blink LED every 2 seconds)

**Description**:
- ESP8266 connected to MQTT via Wi-Fi
- LED blinks every 2 seconds via MQTT commands sent from mac's script

**Purpose**:
- Measure the energy impact of periodic MQTT communication

**Observations**:
- Regular current spikes corresponding to message exchanges
- Increased average and total consumption compared to idle modes

**Plots**:

- Signed current:
  ![MQTT 2s Signed Current](plots/signed_current/led_blink_mqtt_2seconds_signed_current.png)
- Absolute current:
  ![MQTT 2s Absolute Current](plots/total_current/led_blink_mqtt_2seconds_absolute_current.png)

---

### 4.4 Consumption – MQTT Connected (Blink LED every 0.3 seconds)

**Description**:
- ESP8266 connected to MQTT via Wi-Fi
- LED blinks every 0.3 seconds via MQTT commands sent from mac's script

- **Purpose**:
- Analyze the impact of high-frequency MQTT messaging

**Observations**:
- Surprisingly, there is not much a difference between the two. The spikes are even a bit smaller on this one.

**Plots**:

- Signed current:
  ![MQTT 0.3s Signed Current](plots/signed_current/led_blink_mqtt_0.3seconds_signed_current.png)
- Absolute current:
  ![MQTT 0.3s Absolute Current](plots/total_current/led_blink_mqtt_0.3seconds_absolute_current.png)

---

### 4.4 Consumption – MQTT disconnection

**Description**:
- ESP8266 connected to MQTT via Wi-Fi but wifi is disconnected at 100s
- LED blinks every 0.3 seconds via MQTT commands sent from mac's script when possible

- **Purpose**:
- Analyze the impact of disconnection on energy consumption

**Observations**:
- Power consumption seems to go down after some time when Wi-Fi is disconnected.

**Plots**:

- Signed current:
  ![MQTT wifi_disconnect Signed Current](plots/signed_current/led_blink_wifi_disconnect_signed_current.png)
- Absolute current:
  ![MQTT wifi_disconnect Absolute Current](plots/total_current/led_blink_mqtt_0.3seconds_absolute_current.png)

---

### 4.6 Consumption – Network Stress (High Incoming Traffic)

**Description**:
- ESP8266 connected to MQTT via Wi-Fi
- Subjected to a high rate of incoming messages (ping / DoS-like scenario)

**Purpose**:
- Evaluate the effect of network stress on energy consumption

**Observations**:
- Sustained high current draw
- Highest peak and total charge among all experiments

**Plots**:

- Signed current:
  ![DoS Signed Current](plots/signed_current/led_blink_mqtt_and_dos_attack_signed_current.png)
- Absolute current:
  ![DoS Absolute Current](plots/total_current/led_blink_mqtt_and_dos_attack_absolute_current.png)

---

## 5. Global Comparison

A global comparison plot is used to visually compare all experiments on the same scale.

- Signed current:
  ![Signed Current](plots/signed_current/aggregated_signed_current.png)
- Absolute current:
  ![Absolute Current](plots/total_current/aggregated_absolute_current.png)

**Metrics compared**:

* Absolute current over time
* Average current
* Peak current

| Experiment                         | Total Charge (C) | Average Current (A) | Peak Current (A) |
|-----------------------------------|------------------|---------------------|------------------|
| led_blink_mqtt_and_dos_attack     | 108.09           | 0.182               | 0.660            |
| led_blink_wifi_disconnect         | 89.91            | 0.151               | 0.660            |
| led_blink_mqtt_2seconds           | 97.98            | 0.165               | 0.660            |
| led_blink_mqtt_0.3seconds         | 94.95            | 0.160               | 0.560            |
| led_off                           | 57.29            | 0.096               | 0.510            |
| led_on                            | 63.19            | 0.106               | 0.460            |

In addition to time-domain visualization, three quantitative metrics were extracted from each experiment: the total charge consumption, the average current, and the peak current. The total charge, expressed in coulombs, reflects the cumulative electrical demand over the duration of each experiment and serves as a strong indicator of battery impact. The average current provides a normalized view of consumption that is independent of experiment duration, while the peak current highlights the maximum instantaneous demand and is critical for power supply sizing and system stability.

The results show a clear hierarchy between the different scenarios. Experiments involving intensive network activity, such as the MQTT-based blinking and the high incoming traffic scenario, exhibit both higher average currents and significantly larger total charge consumption compared to idle configurations. The network stress experiment presents the highest total charge and peak current, confirming that sustained communication and message handling dominate energy usage. Conversely, the LED on and LED off scenarios demonstrate that the LED itself contributes only marginally to overall consumption when compared to Wi-Fi and protocol overhead.

The aggregated plots presented below visually reinforce these observations by placing all experiments on the same axes. They reveal not only differences in average consumption levels but also distinct current patterns, such as periodic spikes during MQTT communication and sustained elevated current under network stress. Together, these quantitative and visual comparisons provide a comprehensive understanding of how software behavior and network conditions directly influence the energy profile of the ESP8266.

---

## 6. Key Takeaways

* Wi‑Fi and MQTT communication dominate energy consumption
* LED state has minimal impact compared to network activity
* High-frequency messaging dramatically increases power usage
* Peak current values are critical for power supply sizing

---

## 7. Project Structure

```text
energy_analysis/
├── dataset/ -- Raw input data from experiments
├── data_exploitation/ -- Scripts to analyze and plot data
├── plots/ -- Generated plots
│   ├── signed_current/
│   └── total_current/
└── experimentation_codes/ -- Code used for experiments
```

---

## 8. Future Work

* Convert charge to **energy (J / Wh)** using voltage
* Measure power under deep sleep modes
* Compare different protocols such as MQTT with HTTP or CoAP

---

*End of document*
