from flask import Flask, jsonify
import threading
import time
import stomp
import os

# --- Configuración Flask ---
app = Flask(__name__)
contador = 0
status = {"mensajes_enviados": 0, "connected": False, "hostname": os.getenv("HOSTNAME")}

@app.route('/status')
def get_status():
    # Devuelve también el hostname del contenedor
    return jsonify(status)

# --- Configuración ActiveMQ ---
ACTIVEMQ_HOST = os.getenv("ACTIVEMQ_HOST", "activemq")
ACTIVEMQ_PORT = int(os.getenv("ACTIVEMQ_PORT", 61613))
QUEUE_NAME = os.getenv("QUEUE_NAME", "/queue/test")

def enviar_mensajes():
    global contador
    while True:
        try:
            conn = stomp.Connection([(ACTIVEMQ_HOST, ACTIVEMQ_PORT)])
            conn.connect(wait=True)
            status["connected"] = True
            mensaje = f"Hola Boris saluda {os.getenv('HOSTNAME')} #{contador+1}"
            conn.send(body=mensaje, destination=QUEUE_NAME)
            contador += 1
            status["mensajes_enviados"] = contador
            print(f"Mensaje enviado: {mensaje}")
            conn.disconnect()
        except Exception as e:
            print(f"Error enviando mensaje ({e})")
            status["connected"] = False
        time.sleep(5)  # cada 5 segundos

# --- Ejecutar Flask en un hilo separado ---
def run_flask():
    app.run(host="0.0.0.0", port=8080)

threading.Thread(target=run_flask, daemon=True).start()
threading.Thread(target=enviar_mensajes, daemon=True).start()

# Mantener el script corriendo
while True:
    time.sleep(1)

