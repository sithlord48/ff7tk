//    SPDX-FileCopyrightText: 2026 Arzel Jérôme <myst6re@gmail.com>
//    SPDX-License-Identifier: LGPL-3.0-or-later

#include <QtTest>

#include "WindowBinFile_test.h"
#include "../../src/utils/GZIP.h"

QByteArray WindowBinFile_Tests::section(const QByteArray &data, quint16 type)
{
    const QByteArray compressed = GZIP::compress(data, 8);
    const quint16 header[3] = { quint16(compressed.size()), quint16(data.size()), type };
    return QByteArray(reinterpret_cast<const char *>(header), sizeof(header)) + compressed;
}

void WindowBinFile_Tests::checkSave(const QByteArray &inData, bool jp)
{
    WindowBinFile windowBin;
    QVERIFY(windowBin.open(inData));
    QCOMPARE(windowBin.isJp(), jp);
    QByteArray outData;
    QVERIFY(windowBin.save(outData));

    WindowBinFile savedWindowBin;
    QVERIFY(savedWindowBin.open(outData));
    QCOMPARE(savedWindowBin.isJp(), jp);
    QCOMPARE(savedWindowBin.image(WindowBinFile::White), windowBin.image(WindowBinFile::White));
    for (int table = 0; table < windowBin.tableCount(); ++table) {
        for (int id = 0; id < WindowBinFile::tableSize(table); ++id) {
            QCOMPARE(savedWindowBin.charWidth(table, id), windowBin.charWidth(table, id));
            QCOMPARE(savedWindowBin.charLeftPadding(table, id), windowBin.charLeftPadding(table, id));
        }
    }
}

void WindowBinFile_Tests::test_save()
{
    checkSave(section(_timData, 0) + section(_timData, 0) + section(_charWidthData, 1), false);
}

void WindowBinFile_Tests::test_saveJp()
{
    checkSave(section(_timData, 0) + section(_timData, 0) + section(_timData, 0) + section(_charWidthData, 1), true);
}

void WindowBinFile_Tests::test_saveInvalid()
{
    WindowBinFile windowBin;
    QByteArray outData;
    QVERIFY(!windowBin.save(outData));
    QVERIFY(outData.isEmpty());
}

QTEST_MAIN(WindowBinFile_Tests)
