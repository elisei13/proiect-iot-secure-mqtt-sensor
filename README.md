# Sistem IoT Securizat cu MQTT peste TLS (MQTTS)

Proiect realizat pentru facultate, demonstrând achiziția de date de la un senzor hardware și transmiterea acestora securizat către un broker MQTT.

## Arhitectura Sistemului
* **Dispozitiv Edge (Colegul A):** ESP32 + Senzor, conectat prin Wi-Fi, transmitere JSON peste MQTTS (port `8883`).
* **Broker & Securitate (Colegul B):** Eclipse Mosquitto cu autentificare pe bază de utilizator/parolă, ACL și criptare TLSv1.2/1.3 folosind certificate self-signed (OpenSSL).

## Structura Proiectului
* `/firmware` - Codul sursă C++ pentru ESP32.
* `/server` - Configurația Mosquitto, reguli ACL și scripturi de generare certificate.
* `/docs` - Schema electrică și capturi de validare (Wireshark, MQTT Explorer).