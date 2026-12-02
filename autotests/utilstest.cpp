// SPDX-FileCopyrightText: 2026 Athishaya Jeevakaran <athishaya2004@gmail.com>
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "../src/annotations/utils.h"
#include <QObject>
#include <QRectF>
#include <QTest>
#include <cmath>

class UtilsTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testRectAspectRatioedBounds();
    void testRectAspectRatioedNegativeSize();
    void testRectAspectRatioedForHandleFullHeight();
    void testRectAspectRatioedForHandleCornerBounds();
    void testRectAspectRatioedForHandleEdgeSlide();
};

void UtilsTest::testRectAspectRatioedBounds()
{
    const QRectF bounds(0, 0, 1920, 1080);
    const qreal ratio = 7.0 / 5.0;

    // Dragging wider than full-height 7:5 allows must scale both dimensions inside bounds.
    const QRectF wideDrag = Utils::rectAspectRatioed(QRectF(200, 0, 1800, 1080), ratio, bounds);
    QVERIFY(bounds.contains(wideDrag));
    QVERIFY(std::abs(wideDrag.width() / wideDrag.height() - ratio) < 1e-6);
    QVERIFY(qFuzzyCompare(wideDrag.height(), 1080.0));
    QVERIFY(qFuzzyCompare(wideDrag.width(), 1080.0 * ratio));

    // Switching from full-height 7:5 to 1:1 square must stay within canvas height.
    const QRectF switched = Utils::rectAspectRatioed(QRectF(100, 0, 700, 500), 1.0, QRectF(0, 0, 1000, 500));
    QVERIFY(QRectF(0, 0, 1000, 500).contains(switched));
    QVERIFY(qFuzzyCompare(switched.width(), 500.0));
    QVERIFY(qFuzzyCompare(switched.height(), 500.0));
}

void UtilsTest::testRectAspectRatioedNegativeSize()
{
    const QRectF bounds(0, 0, 1000, 500);
    const qreal ratio = 7.0 / 5.0;

    // Mixed-sign drag (e.g., dragging up-right or down-left) must not produce NaN.
    const QRectF upRight = Utils::rectAspectRatioed(QRectF(500, 300, 400, -400), ratio, bounds);
    const QRectF normalized = upRight.normalized();
    QVERIFY(std::isfinite(normalized.width()) && std::isfinite(normalized.height()));
    QVERIFY(bounds.contains(normalized));
    QVERIFY(std::abs(normalized.width() / normalized.height() - ratio) < 1e-6);
}

void UtilsTest::testRectAspectRatioedForHandleFullHeight()
{
    const QRectF bounds(0, 0, 1000, 500);
    const qreal ratio = 7.0 / 5.0;

    // Right handle pulled further right when already at full height must keep 7:5 inside bounds.
    const QRectF res = Utils::rectAspectRatioedForHandle(QRectF(100, 0, 800, 500), ratio, Qt::RightEdge, bounds);
    QVERIFY(bounds.contains(res));
    QVERIFY(qFuzzyCompare(res.x(), 100.0));
    QVERIFY(qFuzzyCompare(res.height(), 500.0));
    QVERIFY(qFuzzyCompare(res.width(), 500.0 * ratio));
}

void UtilsTest::testRectAspectRatioedForHandleCornerBounds()
{
    const QRectF bounds(0, 0, 1000, 500);
    const qreal ratio = 7.0 / 5.0;

    // Bottom-right corner dragged past bottom edge keeps top-left anchored and preserves ratio.
    const QRectF br = Utils::rectAspectRatioedForHandle(QRectF(100, 50, 840, 600), ratio, Qt::BottomEdge | Qt::RightEdge, bounds);
    QVERIFY(bounds.contains(br));
    QVERIFY(qFuzzyCompare(br.x(), 100.0));
    QVERIFY(qFuzzyCompare(br.y(), 50.0));
    QVERIFY(qFuzzyCompare(br.bottom(), 500.0));
    QVERIFY(std::abs(br.width() / br.height() - ratio) < 1e-6);

    // Top-left corner dragged past top/left edges keeps bottom-right anchored and preserves ratio.
    const QRectF tl = Utils::rectAspectRatioedForHandle(QRectF(-50, -100, 290, 250), ratio, Qt::TopEdge | Qt::LeftEdge, bounds);
    QVERIFY(bounds.contains(tl));
    QVERIFY(qFuzzyCompare(tl.right(), 240.0));
    QVERIFY(qFuzzyCompare(tl.bottom(), 150.0));
    QVERIFY(std::abs(tl.width() / tl.height() - ratio) < 1e-6);
}

void UtilsTest::testRectAspectRatioedForHandleEdgeSlide()
{
    const QRectF bounds(0, 0, 1000, 800);
    const qreal ratio = 7.0 / 5.0;

    // Dragging right edge while touching top shifts down into available vertical space cleanly.
    const QRectF res = Utils::rectAspectRatioedForHandle(QRectF(100, 0, 420, 200), ratio, Qt::RightEdge, bounds);
    QVERIFY(bounds.contains(res));
    QVERIFY(qFuzzyCompare(res.x(), 100.0));
    QVERIFY(qFuzzyCompare(res.y(), 0.0));
    QVERIFY(qFuzzyCompare(res.width(), 420.0));
    QVERIFY(qFuzzyCompare(res.height(), 300.0));
}

QTEST_MAIN(UtilsTest)

#include "utilstest.moc"
