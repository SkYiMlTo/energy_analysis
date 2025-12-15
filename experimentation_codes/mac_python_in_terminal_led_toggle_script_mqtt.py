import time
import paho.mqtt.client as mqtt

broker = "192.168.2.184"
port = 1883
topic = "home/esp8266/led"

client = mqtt.Client(client_id="python_mqtt_sender", callback_api_version=1)
client.connect(broker, port, 60)

state = True

try:
    while True:
        msg = "ON" if state else "OFF"
        client.publish(topic, msg)
        print(f"Sent: {msg}")
        state = not state
        time.sleep(0.3)  # Tempo
except KeyboardInterrupt:
    print("Exiting...")
    client.disconnect()

