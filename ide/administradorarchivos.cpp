#include "administradorarchivos.h"

QString administradorArchivos::abrirArchivo(const QString &fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QFile::Text)) {
        return QString(); // Devuelve vacío si falla
    }

    QTextStream in(&file);
    QString text = in.readAll();
    file.close();
    return text;
}

bool administradorArchivos::guardarArchivo(const QString &fileName, const QString &contenido) {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QFile::Text)) {
        return false;
    }

    QTextStream out(&file);
    out << contenido;
    file.close();
    return true;
}

bool administradorArchivos::eliminarArchivo(const QString &fileName) {
    QFile file(fileName);
    return file.remove();
}
