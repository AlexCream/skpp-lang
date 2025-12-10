# Imagen base ligera con herramientas esenciales
FROM ubuntu:22.04

# Evita prompts interactivos
ENV DEBIAN_FRONTEND=noninteractive

# Instalar compiladores, Flex, Bison y herramientas de desarrollo
RUN apt-get update && apt-get install -y \
    build-essential \
    flex \
    bison \
    g++ \
    make \
    vim \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

# Carpeta de trabajo
WORKDIR /app

# Comando por defecto
CMD ["/bin/bash"]
