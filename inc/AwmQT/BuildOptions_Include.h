#pragma once

//QtCore
#include <QtCore/QSettings>
#include <QtCore/QStandardPaths>
#include <QtCore/QDebug>
#include <QtCore/QProcess>
#include <QtCore/QSharedPointer>
#include <QtCore/QScopedPointer>
#include <QtCore/QSortFilterProxyModel>
#include <QtCore/QAbstractTableModel>

#include <QtCore/QList>
// QSet for view-hierarchy cycle keys. Added: 12.10.2026
#include <QtCore/QSet>
#include <QtCore/QMap>
#include <QtCore/QPair>
#include <QtCore/QPointF>
#include <QtCore/QStack>
#include <QtCore/QVector>
#include <QtCore/QRegularExpression>
#include <QtCore/QRegularExpressionMatch>
#include <QtCore/QRegularExpressionMatchIterator>

#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QStringView>

#include <QtCore/QXmlStreamWriter>
#include <QtCore/QPoint>
#include <QtCore/QRectF>
#include <QtCore/QModelIndex>
// QAbstractItemModel for MetroTestCaseSelectDialog row snapshot. Added: 16.11.2026
#include <QtCore/QAbstractItemModel>
#include <QtCore/QFileInfo>
#include <QtCore/QDir>
#include <QtCore/QDirIterator>
#include <QtCore/QTemporaryDir>
#include <QtCore/QFile>
#include <QtCore/QTextStream>
#include <QtCore/QMimeData>
#include <QtCore/QUrl>
// QUuid for Design Wrapper parameter ids. Added: 02.11.2026
#include <QtCore/QUuid>
#include <QtCore/QDate>
#include <QtCore/QTime>
#include <QtCore/QVariant> 
#include <QtCore/qglobal.h>
#include <QtCore/QDataStream>
#include <QtCore/QDateTime>
#include <QtCore/QRandomGenerator>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonParseError>
#include <QtCore/QJsonValue>
#include <QtCore/QFuture>
#include <QtCore/QFutureWatcher>
#include <QtCore/QThread>
#include <QtCore/qmath.h>
#include <QtCore/QEvent>
#include <QtCore/QEventLoop>
#include <QtCore/QAbstractAnimation>
#include <QtCore/QEasingCurve>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QSequentialAnimationGroup>

#include <QtConcurrent/QtConcurrent>


//QtGui
#include <QtGui/QRegularExpressionValidator>
#include <QtGui/QAction>
#include <QtGui/QMouseEvent>
#include <QtGui/QHoverEvent>
#include <QtGui/QPaintEvent>
#include <QtGui/QResizeEvent>
#include <QtGui/QKeyEvent>
#include <QtGui/QKeySequence>
#include <QtGui/QShortcut>
#include <QtGui/QWindow>
#include <QtGui/QContextMenuEvent>
#include <QtGui/QDesktopServices>
#include <QtGui/QDrag>
#include <QtGui/QFileSystemModel>
#include <QtGui/QStandardItem>
#include <QtGui/QUndoCommand>
#include <QtGui/QClipboard>
#include <QtGui/QActionGroup>
#include <QtGui/QHideEvent>
#include <QtGui/QShowEvent>
#include <QtGui/QCloseEvent>
#include <QtGui/QSyntaxHighlighter>
#include <QtGui/QTextCharFormat>
#include <QtGui/QTextCursor>
#include <QtGui/QTextDocument>
#include <QtGui/QColor>
#include <QtGui/QIcon>
#include <QtGui/QPalette>
#include <QtGui/QCursor>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QLinearGradient>
#include <QtGui/QPen>
#include <QtGui/QPixmap>
#include <QtGui/QFont>
#include <QtGui/QFontDatabase>
#include <QtGui/QGuiApplication>
#include <QtGui/QScreen>

//QtWidgets
#include <QtWidgets/QTreeView>
#include <QtWidgets/QBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QToolButton>
#include <QtCore/QTimer>
#include <QtCore/QElapsedTimer>
#include <QtCore/QPointer>
#include <QtCore/QSignalBlocker>
#include <QtWidgets/QApplication>
#include <QtWidgets/QStyle>
#include <QtWidgets/QStyleFactory>
#include <QtWidgets/QProxyStyle>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGraphicsOpacityEffect>
#include <QtWidgets/QGraphicsPolygonItem>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QListView>
#include <QtWidgets/QGraphicsSceneDragDropEvent>
#include <QtWidgets/QStyledItemDelegate>
#include <QtWidgets/QFileIconProvider>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QAbstractItemView>
#include <QtWidgets/QCheckBox>
#include <QtGui/QFontMetrics>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QCompleter>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QWizard>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QFrame>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QTabBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QSplashScreen>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QGraphicsScene>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QFontComboBox>
#include <QtWidgets/QStylePainter>
#include <QtWidgets/QStyleOption>
#include <QtWidgets/QColorDialog>
#include <QtWidgets/QProgressDialog>
#include <QtWidgets/QToolTip>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QItemDelegate>

//QtPrintSupport
#include <QtPrintSupport/QPrinter>
#include <QtPrintSupport/QPrintDialog>


//QtXml
#include <QtXml/QDomNode>
#include <QtXml/QDomDocument>
#include <QtQml/QQmlContext>
// QQmlError for AL_View::Base QML load diagnostics. Added: 22.12.2026
#include <QtQml/QQmlError> 

//QtQuick
#include <QtQuick/QQuickItem> 
#include <QtQuickWidgets/QQuickWidget> 

//QtSvg
#include <QtSvg/QSvgGenerator> 

//QtHelp
#include <QtHelp/QHelpEngine>
#include <QtHelp/QHelpContentWidget>
#include <QtHelp/QHelpSearchEngine>
#include <QtHelp/QHelpSearchQueryWidget>
#include <QtHelp/QHelpSearchResultWidget>

//Network
#include <QtNetwork/QTcpSocket>
