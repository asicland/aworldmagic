# QXlsx shared-library build settings (export). Include after AWM_REPO_ROOT is set.
# Added: 02.09.2026

include($$PWD/QXlsxVersion.pri)

# Trailing slashes required: upstream QXlsx.pri concatenates file names.
QXLSX_PARENTPATH = $$QXlsxPackageRoot/
QXLSX_HEADERPATH = $$QXlsxHeaderRoot/
QXLSX_SOURCEPATH = $$QXlsxSourceRoot/

DEFINES += QT_DEPRECATED_WARNINGS QXlsx_SHAREDLIB QXlsx_EXPORTS
QT += core gui-private

!exists($$QXlsxPriFile) {
    error("QXlsx.pri not found: $$QXlsxPriFile")
}
include($$QXlsxPriFile)
