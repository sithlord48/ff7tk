//    SPDX-FileCopyrightText: 2026 Arzel Jérôme <myst6re@gmail.com>
//    SPDX-License-Identifier: LGPL-3.0-or-later

#include <QtTest>

#include "TimFile_test.h"

void TimFile_Tests::test_save4bpp()
{
    // 1 palette, 8x2 pixels
    const QByteArray inData = QByteArray("\x10\x00\x00\x00\x08\x00\x00\x00", 8)
                              + QByteArray("\x2C\x00\x00\x00\x40\x01\xE1\x01\x10\x00\x01\x00", 12)
                              + QByteArray("\x00\x00\x00\x80\x1F\x00\xE0\x03\x00\x7C\xFF\x7F\xFF\xFF\x34\x12", 16)
                              + QByteArray("\x78\x56\xBC\x9A\xF0\xDE\x21\x43\x65\x87\xA9\xCB\xED\x0F\x11\x11", 16)
                              + QByteArray("\x14\x00\x00\x00\x80\x03\x01\x01\x02\x00\x02\x00", 12)
                              + QByteArray("\x10\x32\x54\x76\x98\xBA\xDC\xFE", 8);
    TimFile tim(inData);
    QVERIFY(tim.isValid());
    QByteArray outData;
    QVERIFY(tim.save(outData));
    QCOMPARE(outData, inData);
}

void TimFile_Tests::test_save8bpp()
{
    // 1 palette, 4x2 pixels
    const QByteArray inData = QByteArray("\x10\x00\x00\x00\x09\x00\x00\x00", 8)
                              + QByteArray("\x0C\x02\x00\x00\x40\x01\xE1\x01\x00\x01\x01\x00", 12)
                              + QByteArray("\x34\x12\x78\xD6", 4).repeated(128)
                              + QByteArray("\x14\x00\x00\x00\x80\x03\x01\x01\x02\x00\x02\x00", 12)
                              + QByteArray("\x00\x01\x7F\x80\xFC\xFD\xFE\xFF", 8);
    TimFile tim(inData);
    QVERIFY(tim.isValid());
    QByteArray outData;
    QVERIFY(tim.save(outData));
    QCOMPARE(outData, inData);
}

QTEST_MAIN(TimFile_Tests)
