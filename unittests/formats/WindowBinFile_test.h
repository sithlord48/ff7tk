//    SPDX-FileCopyrightText: 2026 Arzel Jérôme <myst6re@gmail.com>
//    SPDX-License-Identifier: LGPL-3.0-or-later

#include <QObject>

#include "../../src/formats/WindowBinFile.h"

class WindowBinFile_Tests : public QObject
{
    Q_OBJECT
private slots:
    void test_save();
    void test_saveJp();
    void test_saveInvalid();

private:
    static QByteArray section(const QByteArray &data, quint16 type);
    static void checkSave(const QByteArray &inData, bool jp);

    // 4 bpp, 16 palettes, 8x2 pixels
    const QByteArray _timData = QByteArray("\x10\x00\x00\x00\x08\x00\x00\x00", 8)
                                + QByteArray("\x0C\x02\x00\x00\x40\x01\xE1\x01\x10\x00\x10\x00", 12)
                                + QByteArray("\x34\x12\x78\xD6", 4).repeated(128)
                                + QByteArray("\x14\x00\x00\x00\x80\x03\x01\x01\x02\x00\x02\x00", 12)
                                + QByteArray("\x10\x32\x54\x76\x98\xBA\xDC\xFE", 8);
    const QByteArray _charWidthData = QByteArray("\x03\x48\x0A\x27\x6B\x8C", 6).repeated(217);
};
