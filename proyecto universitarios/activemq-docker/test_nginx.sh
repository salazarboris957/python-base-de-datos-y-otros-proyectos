#!/bin/bash

echo "Probando balanceo Nginx entre productores..."
for i in {1..12}
do
    RESP=$(curl -s http://localhost:8080/status)
    PROD_ID=$(echo $RESP | grep -o '"mensajes_enviados":[0-9]\+' | grep -o '[0-9]\+')
    echo "Petición $i -> mensajes_enviados: $PROD_ID"
    sleep 1
done
