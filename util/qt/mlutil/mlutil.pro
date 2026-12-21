QT -= gui

TEMPLATE = lib
DEFINES += MLUTIL_LIBRARY

# The Debug library is named libmlutild, so that both can be installed.
TARGET = mlutil
CONFIG(debug, debug|release) {
    TARGET = mlutild
    DEFINES += MLE_DEBUG
}
VERSION = 1.0.0

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += MLE_NOT_UTIL_DLL

INCLUDEPATH += $$PWD/../../common/include $$PWD/../../linux/include

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    $$PWD/../../common/src/mlDebug.c \
    $$PWD/../../common/src/MleDsoLoader.cxx \
    $$PWD/../../common/src/MleMemoryManager.cxx \
    $$PWD/../../common/src/mlErrno.c \
    $$PWD/../../common/src/MleTemplate.cxx \
    $$PWD/../../common/src/mlExpandFilename.c \
    $$PWD/../../common/src/mlItoa.c \
    $$PWD/../../common/src/mlLog.c \
    $$PWD/../../common/src/mlLogFile.c \
    $$PWD/../../common/src/mlReadFile.c \
    $$PWD/../../common/src/mlTime.c \
    $$PWD/../../common/src/mlUnique.c \
    $$PWD/../../linux/src/MleLinuxMemoryManager.cxx \
    $$PWD/../../linux/src/MleLinuxPath.cxx

HEADERS += \
    $$PWD/../../common/include/mle/mlArray.h \
    $$PWD/../../common/include/mle/mlAssert.h \
    $$PWD/../../common/include/mle/mlConfig.h \
    $$PWD/../../common/include/mle/mlDebug.h \
    $$PWD/../../common/include/mle/MleDsoLoader.h \
    $$PWD/../../common/include/mle/mle.h \
    $$PWD/../../common/include/mle/MleMemoryManager.h \
    $$PWD/../../common/include/mle/MlePath.h \
    $$PWD/../../common/include/mle/mlErrno.h \
    $$PWD/../../common/include/mle/MleTemplate.h \
    $$PWD/../../common/include/mle/MleUtil.h \
    $$PWD/../../common/include/mle/mlExpandFilename.h \
    $$PWD/../../common/include/mle/mlFileio.h \
    $$PWD/../../common/include/mle/mlItoa.h \
    $$PWD/../../common/include/mle/mlLog.h \
    $$PWD/../../common/include/mle/mlLogFile.h \
    $$PWD/../../common/include/mle/mlMacros.h \
    $$PWD/../../common/include/mle/mlMalloc.h \
    $$PWD/../../common/include/mle/mlReadFile.h \
    $$PWD/../../common/include/mle/mlTime.h \
    $$PWD/../../common/include/mle/mlToken.h \
    $$PWD/../../common/include/mle/mlTrace.h \
    $$PWD/../../common/include/mle/mlTypes.h \
    $$PWD/../../common/include/mle/mlUnique.h

HEADERS += \
    $$PWD/../../linux/include/mle/MleLinuxPath.h \
    $$PWD/../../linux/include/mle/mlPlatformDefs.h

# Make the static library too, from the objects of the shared one.
unix {
    STATIC_LIB = lib$${TARGET}.a
    QMAKE_POST_LINK = $(DEL_FILE) $$STATIC_LIB && $(AR) $$STATIC_LIB $(OBJECTS)
    QMAKE_CLEAN += $$STATIC_LIB
}

# Default rules for deployment, into MLE_ROOT (/opt/MagicLantern if not set).
unix {
    MLE_ROOT = $$(MLE_ROOT)
    isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

    target.path = $$MLE_ROOT/lib
    staticlib.path = $$MLE_ROOT/lib
    staticlib.files = $$OUT_PWD/$$STATIC_LIB
    staticlib.CONFIG += no_check_exist
    headers.path = $$MLE_ROOT/include/mle
    headers.files = $$HEADERS
    INSTALLS += target staticlib headers
}
