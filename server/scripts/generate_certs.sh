#!/bin/bash
# Oprește Git Bash din a modifica automat argumentele cu "/" (ex: /CN=...)
export MSYS_NO_PATHCONV=1

BROKER_IP="10.101.15.7"
CERT_DIR="server/certs"

mkdir -p "$CERT_DIR"

# 1. Generează cheia și certificatul Autorității de Certificare (CA)
openssl req -x509 -nodes -days 365 -newkey rsa:2048 \
  -keyout "$CERT_DIR/ca.key" \
  -out "$CERT_DIR/ca.crt" \
  -subj "/CN=IoT-Project-CA"

# 2. Generează cheia privată și cererea (CSR) pentru Broker
openssl req -nodes -newkey rsa:2048 \
  -keyout "$CERT_DIR/server.key" \
  -out "$CERT_DIR/server.csr" \
  -subj "/CN=$BROKER_IP"

# 3. Creează extensia SAN (obligatorie pentru validarea TLS pe IP și localhost)
cat > "$CERT_DIR/san.ext" <<EOF
authorityKeyIdentifier=keyid,issuer
basicConstraints=CA:FALSE
subjectAltName = IP:$BROKER_IP, DNS:localhost, IP:127.0.0.1
EOF

# 4. Semnează certificatul Brokerului cu CA-ul tău
openssl x509 -req -in "$CERT_DIR/server.csr" \
  -CA "$CERT_DIR/ca.crt" -CAkey "$CERT_DIR/ca.key" -CAcreateserial \
  -out "$CERT_DIR/server.crt" -days 365 -extfile "$CERT_DIR/san.ext"

echo "GATA! Certificatele au fost generate in $CERT_DIR pentru IP: $BROKER_IP"