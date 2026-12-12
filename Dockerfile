FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates cmake g++ make libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --create-home --uid 10001 sisuser \
    && mkdir -p /app/logs \
    && chown -R sisuser:sisuser /app

WORKDIR /app
COPY --from=builder /src/build/sis /usr/local/bin/sis

USER sisuser
CMD ["/usr/local/bin/sis"]
