from flask import Flask, request, jsonify, send_from_directory
import subprocess
import tempfile
import os
import sys

app = Flask(__name__, static_folder='ui')

# ──────────────────────────────────────────────
# Cambia esta ruta al ejecutable de tu compilador
# ──────────────────────────────────────────────
COMPILER_PATH = os.path.join(os.path.dirname(__file__), "mi_compilador")

@app.route('/')
def index():
    return send_from_directory('ui', 'index.html')

@app.route('/<path:path>')
def static_files(path):
    return send_from_directory('ui', path)

@app.route('/compile', methods=['POST'])
def compile_code():
    data = request.get_json()
    source_code = data.get('code', '')

    if not source_code.strip():
        return jsonify({'success': False, 'error': 'El código está vacío.', 'stdout': '', 'ast': ''})

    # Escribir el código fuente en un archivo temporal
    with tempfile.NamedTemporaryFile(mode='w', suffix='.txt', delete=False, encoding='utf-8') as tmp:
        tmp.write(source_code)
        tmp_path = tmp.name

    try:
        result = subprocess.run(
            [COMPILER_PATH, tmp_path],
            capture_output=True,
            text=True,
            timeout=10,
            encoding='utf-8',
            errors='replace'
        )

        stdout = result.stdout.strip()
        stderr = result.stderr.strip()
        success = result.returncode == 0

        # Separar la salida del compilador: mensajes de traza vs AST
        # El AST viene después de ">> Análisis Exitoso. Mostrando AST:"
        ast_output = ''
        trace_output = ''

        if success and stdout:
            marker = '>> Análisis Exitoso. Mostrando AST:'
            if marker in stdout:
                parts = stdout.split(marker, 1)
                trace_output = parts[0].strip()
                ast_output   = parts[1].strip()
            else:
                trace_output = stdout

        return jsonify({
            'success': success,
            'trace':   trace_output,
            'ast':     ast_output,
            'error':   stderr if not success else '',
            'stdout':  stdout
        })

    except subprocess.TimeoutExpired:
        return jsonify({'success': False, 'error': 'Tiempo de ejecución agotado (>10s).', 'trace': '', 'ast': ''})
    except FileNotFoundError:
        return jsonify({'success': False, 'error': f'No se encontró el compilador en: {COMPILER_PATH}\nAsegúrate de que compilador.exe esté en la misma carpeta que server.py', 'trace': '', 'ast': ''})
    except Exception as e:
        return jsonify({'success': False, 'error': str(e), 'trace': '', 'ast': ''})
    finally:
        os.unlink(tmp_path)

if __name__ == '__main__':
    print("╔══════════════════════════════════════╗")
    print("║   Compilador UI  —  servidor Flask   ║")
    print("╠══════════════════════════════════════╣")
    print(f"║  Compilador: {COMPILER_PATH[:25]:<25} ║")
    print("║  Abre:  http://localhost:5000        ║")
    print("╚══════════════════════════════════════╝")
    app.run(debug=False, port=5000)
