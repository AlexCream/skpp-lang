# Compilador UI — Guía rápida

## Estructura del proyecto

```
mi_compilador/
├── compilador.exe        ← Tu binario (¡renombra aquí!)
├── server.py             ← Servidor Flask (NO modificar ruta)
├── iniciar.bat           ← Doble clic para arrancar
└── ui/
    └── index.html        ← Interfaz web
```

## Primeros pasos

### 1. Coloca tu ejecutable
Copia tu `compilador.exe` (o como se llame) en la misma carpeta que `server.py`.

Si tu ejecutable tiene otro nombre, abre `server.py` y cambia la línea:
```python
COMPILER_PATH = os.path.join(os.path.dirname(__file__), "compilador.exe")
# Ejemplo si se llama diferente:
COMPILER_PATH = os.path.join(os.path.dirname(__file__), "mi_parser.exe")
```

### 2. Instala Python (si no lo tienes)
Descarga desde https://python.org/downloads  
**Importante:** marca "Add Python to PATH" al instalar.

### 3. Arranca
1.-Crear entorno
  python -m venv venv
2.-inicializar
  source venv/bin/activate.fish
3.-Dirigirse la ruta de server.py
 cd "ruta de server.py"
4.-ejecutar
  python server.py
```

### 4. Abre el navegador
Ve a → **http://localhost:5000**

---

## Uso desde VSCodium

1. Abre la carpeta del proyecto en VSCodium
2. Abre una terminal integrada (`` Ctrl+` ``)
3. Ejecuta: `python server.py`
4. La URL aparece en la terminal → abre en tu navegador

---

## Atajos de teclado

| Atajo         | Acción          |
|---------------|-----------------|
| `Ctrl+Enter`  | Compilar        |
| `Tab`         | Indentar (4 esp)|

---

## Características de la UI

- **Editor** con números de línea y soporte Tab
- **Consola** — muestra errores con línea y columna exacta
- **Traza** — muestra las reducciones del parser (Bison)
- **Árbol AST** — visualiza el árbol con colores por tipo de nodo:
  - 🔵 Azul: funciones (`func`)
  - 🟣 Morado: variables/declaraciones
  - 🟠 Naranja: estructuras de control (`if`, `while`, `for`)
  - 🟢 Verde: literales (números, strings, booleans)
  - 🔴 Rojo-naranja: I/O (`print`, `scan`)
  - 🩷 Rosa: structs

---

## Cómo funciona

```
Navegador  →  POST /compile  →  Flask  →  compilador.exe archivo_temp.txt
                                                  ↓
Navegador  ←  JSON resultado  ←  Flask  ←  stdout + stderr
```

El servidor escribe el código del editor en un archivo temporal,
llama a tu compilador, captura stdout/stderr y los devuelve al navegador.
