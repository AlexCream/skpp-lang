#ifndef ADMINISTRADORARCHIVOS_H
#define ADMINISTRADORARCHIVOS_H

#include <QString>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

class administradorArchivos
{
public:
    static QString abrirArchivo(const QString &fileName);
    static bool guardarArchivo(const QString &fileName, const QString &contenido);
    static bool eliminarArchivo(const QString &fileName);
    administradorArchivos();
};

#endif // FILEMANAGER_H
