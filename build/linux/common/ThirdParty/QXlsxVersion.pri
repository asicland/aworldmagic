# QXlsx upstream version path (Pattern A SSOT, Linux).
# Upgrade: change QXlsxVersionDir only (e.g. QXlsx-1.6.0).
# Added: 02.09.2026

isEmpty(AWM_REPO_ROOT) {
    error("AWM_REPO_ROOT must be set before including QXlsxVersion.pri")
}

QXlsxVersionDir = QXlsx-1.5.1
QXlsxPackageRoot = $$AWM_REPO_ROOT/opensource/$$QXlsxVersionDir
QXlsxRoot = $$QXlsxPackageRoot/QXlsx
QXlsxHeaderRoot = $$QXlsxRoot/header
QXlsxSourceRoot = $$QXlsxRoot/source
QXlsxPriFile = $$QXlsxRoot/QXlsx.pri
