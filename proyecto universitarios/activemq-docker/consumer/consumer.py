from flask import Flask, jsonify
import threading
import time
import stomp
import os

# Flask app para status
app = Flask(__name__)
status = {"connected": True, "messages_received": 0}

@app.route("/status")
def get_status():
    return jsonify(status)

def run_flask():
    app.run(host="0.0.0.0", port=8080)

threading.Thread(target=run_flask, daemon=True).start()

# Código del consumidor con STOMP
class MyListener(stomp.ConnectionListener):
    def on_message(self, frame):
        print(f"Mensaje recibido: {frame.body}")
        status["messages_received"] += 1  
        time.sleep(10)  # <

ACTIVEMQ_HOST = os.getenv("ACTIVEMQ_HOST", "activemq")
ACTIVEMQ_PORT = int(os.getenv("ACTIVEMQ_PORT", 61613))
QUEUE_NAME = os.getenv("QUEUE_NAME", "/queue/test")

while True:
    try:
        conn = stomp.Connection([(ACTIVEMQ_HOST, ACTIVEMQ_PORT)])
        conn.set_listener("", MyListener())
        conn.connect(wait=True)
        conn.subscribe(destination=QUEUE_NAME, id=1, ack="auto")
        print("Conectado al broker (modo lento)")
        while True:
            time.sleep(1)
    except Exception as e:
        print(f"Error conectando ({e}), reintentando en 5s...")
        status["connected"] = False
        time.sleep(5)

