/*
 * Copyright (C) 2026 kImageAnnotator contributors
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "AnnotationItemRenderingTest.h"

#include <QGraphicsScene>

#include "tests/utils/TestRunner.h"
#include "src/annotations/items/AnnotationLine.h"
#include "src/annotations/items/AnnotationRect.h"

using kImageAnnotator::AbstractAnnotationItem;
using kImageAnnotator::AnnotationLine;
using kImageAnnotator::AnnotationProperties;
using kImageAnnotator::AnnotationRect;
using kImageAnnotator::FillModes;
using kImageAnnotator::PropertiesPtr;

namespace {

PropertiesPtr createProperties(int width)
{
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, width));
	properties->setFillType(FillModes::BorderAndNoFill);
	properties->setShadowEnabled(false);
	properties->setOpacity(1.0);
	return properties;
}

QImage render(AbstractAnnotationItem *item)
{
	QGraphicsScene scene(0, 0, 100, 100);
	scene.addItem(item);
	QImage image(100, 100, QImage::Format_ARGB32_Premultiplied);
	image.fill(Qt::white);
	QPainter painter(&image);
	scene.render(&painter);
	painter.end();
	scene.removeItem(item);
	return image;
}

// Number of fully colored pixels, starting at the position and moving by the step
int strokeWidth(const QImage &image, QPoint position, const QPoint &step)
{
	auto count = 0;
	for (auto i = 0; i < 20; i++, position += step) {
		if (image.pixelColor(position) == QColor(Qt::red)) {
			count++;
		}
	}
	return count;
}

void addWidths()
{
	QTest::addColumn<int>("width");
	for (auto width = 1; width <= 6; width++) {
		QTest::newRow(qPrintable(QString::number(width))) << width;
	}
}

} // namespace

void AnnotationItemRenderingTest::TestPaint_Should_DrawFullStrokeOfLine_When_ShadowDisabled_data()
{
	addWidths();
}

void AnnotationItemRenderingTest::TestPaint_Should_DrawFullStrokeOfLine_When_ShadowDisabled()
{
	QFETCH(int, width);
	AnnotationLine vertical(QPointF(50, 20), createProperties(width));
	vertical.init();
	vertical.addPoint(QPointF(50, 80), false);
	AnnotationLine horizontal(QPointF(20, 50), createProperties(width));
	horizontal.init();
	horizontal.addPoint(QPointF(80, 50), false);

	auto verticalImage = render(&vertical);
	auto horizontalImage = render(&horizontal);

	QCOMPARE(strokeWidth(verticalImage, QPoint(40, 50), QPoint(1, 0)), width);
	QCOMPARE(strokeWidth(horizontalImage, QPoint(50, 40), QPoint(0, 1)), width);
}

void AnnotationItemRenderingTest::TestPaint_Should_DrawAllSidesOfRect_When_ShadowDisabled_data()
{
	addWidths();
}

void AnnotationItemRenderingTest::TestPaint_Should_DrawAllSidesOfRect_When_ShadowDisabled()
{
	QFETCH(int, width);
	AnnotationRect rect(QPointF(20, 20), createProperties(width));
	rect.init();
	rect.addPoint(QPointF(80, 80), false);

	auto image = render(&rect);

	QCOMPARE(strokeWidth(image, QPoint(10, 50), QPoint(1, 0)), width);
	QCOMPARE(strokeWidth(image, QPoint(50, 10), QPoint(0, 1)), width);
	QCOMPARE(strokeWidth(image, QPoint(70, 50), QPoint(1, 0)), width);
	QCOMPARE(strokeWidth(image, QPoint(50, 70), QPoint(0, 1)), width);
}

TEST_MAIN(AnnotationItemRenderingTest);
