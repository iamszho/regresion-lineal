FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y \
    g++ \
    libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY regresion_lineal.cpp .

RUN g++ regresion_lineal.cpp -o regresion_lineal -I/usr/include/postgresql -lpq

CMD ["./regresion_lineal"]
