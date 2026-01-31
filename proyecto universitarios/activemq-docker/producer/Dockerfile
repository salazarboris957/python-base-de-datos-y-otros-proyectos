FROM python:3.11-slim

WORKDIR /app


COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

# Instalar curl 
RUN apt-get update && apt-get install -y curl && rm -rf /var/lib/apt/lists/*

# Copiar el script del productor
COPY producer.py .

# Ejecutar el script al iniciar el contenedor
CMD ["python", "producer.py"]

