//    SPDX-FileCopyrightText: 2026 Arzel Jérôme <myst6re@gmail.com>
//    SPDX-License-Identifier: LGPL-3.0-or-later

#include <QObject>

#include "../../src/formats/TimFile.h"

class TimFile_Tests : public QObject
{
    Q_OBJECT
private slots:
    void test_save4bpp();
    void test_save8bpp();
};
