/*
 * Copyright (C) 2018 Damir Porobic <damir.porobic@gmx.com>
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

#include "AnnotationAreaTest.h"

#include <QGraphicsPixmapItem>
#include <QPainter>

static QGraphicsPixmapItem *backgroundPixmapItem(QGraphicsScene *scene)
{
	for (auto item : scene->items()) {
		auto pixmapItem = dynamic_cast<QGraphicsPixmapItem *>(item);
		if (pixmapItem != nullptr) {
			return pixmapItem;
		}
	}
	return nullptr;
}

static int coloredPixelsInRow(const QImage &image, int y, int fromX, int toX)
{
	auto count = 0;
	for (auto x = fromX; x < toX; x++) {
		if (image.pixelColor(x, y) != QColor(Qt::white)) {
			count++;
		}
	}
	return count;
}

static int coloredPixelsInColumn(const QImage &image, int x, int fromY, int toY)
{
	auto count = 0;
	for (auto y = fromY; y < toY; y++) {
		if (image.pixelColor(x, y) != QColor(Qt::white)) {
			count++;
		}
	}
	return count;
}

void AnnotationAreaTest::ExportAsImage_Should_ExportImage_When_ImageSet()
{
	QPixmap pixmap(QSize(400, 400));
	pixmap.fill(QColor(Qt::green));
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard,nullptr);
	annotationArea.loadImage(pixmap);

	auto resultImage = annotationArea.image();

	auto expectedImage = pixmap.toImage().convertToFormat(QImage::Format_ARGB32_Premultiplied);
	QCOMPARE(expectedImage, resultImage);
}

void AnnotationAreaTest::ExportAsImage_Should_ExportEmptyImage_When_NoImageSet()
{
	MockDefaultParameters p;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&p.config, &p.settingsProvider, scalerMock, &p.zoomValueProvider, itemClipboard, nullptr);

	auto resultImage = annotationArea.image();

	QCOMPARE(QImage(), resultImage);
}

void AnnotationAreaTest::ExportAsImage_Should_ExportUnscaledImage_When_ScalingEnabled()
{
	auto scaleFactor = 1.5;
	QPixmap pixmap(QSize(400, 400));
	pixmap.fill(QColor(Qt::green));
	MockDefaultParameters p;
	auto scalerMock = new MockDevicePixelRatioScaler();
	scalerMock->setScaleFactor(scaleFactor);
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&p.config, &p.settingsProvider, scalerMock, &p.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);

	auto resultImage = annotationArea.image();

	QCOMPARE(resultImage, pixmap.toImage().convertToFormat(QImage::Format_ARGB32_Premultiplied));
}

void AnnotationAreaTest::ExportAsImage_Should_DrawAllSidesOfRectWithSameWidth_When_RectHasNoFill_data()
{
	QTest::addColumn<int>("width");

	QTest::newRow("width 1") << 1;
	QTest::newRow("width 2") << 2;
	QTest::newRow("width 3") << 3;
	QTest::newRow("width 4") << 4;
	QTest::newRow("width 5") << 5;
}

void AnnotationAreaTest::ExportAsImage_Should_DrawAllSidesOfRectWithSameWidth_When_RectHasNoFill()
{
	QFETCH(int, width);
	QPixmap pixmap(QSize(100, 100));
	pixmap.fill(QColor(Qt::white));
	MockDefaultParameters p;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&p.config, &p.settingsProvider, scalerMock, &p.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, width));
	properties->setFillType(FillModes::BorderAndNoFill);
	properties->setShadowEnabled(false);
	auto rectItem = new AnnotationRect(QPointF(20, 20), properties);
	rectItem->addPoint(QPointF(80, 60), false);
	rectItem->init();
	annotationArea.addAnnotationItem(rectItem);

	auto resultImage = annotationArea.image();

	QCOMPARE(coloredPixelsInRow(resultImage, 40, 0, 50), width);
	QCOMPARE(coloredPixelsInRow(resultImage, 40, 50, 100), width);
	QCOMPARE(coloredPixelsInColumn(resultImage, 50, 0, 40), width);
	QCOMPARE(coloredPixelsInColumn(resultImage, 50, 40, 100), width);
}

void AnnotationAreaTest::AddAnnotationItem_Should_AddAnnotationItemToScene()
{
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, 2));
	QPointF p1(10, 10);
	QPointF p2(20, 20);
	auto lineItem = new AnnotationLine(p1, properties);
	lineItem->addPoint(p2, false);
	MockDefaultParameters p;
	auto scalerMock = new MockDevicePixelRatioScaler();
	AnnotationArea annotationArea(&p.config, &p.settingsProvider, scalerMock, &p.zoomValueProvider, nullptr, nullptr);

	annotationArea.addAnnotationItem(lineItem);

	QCOMPARE(annotationArea.items().contains(lineItem), true);
}

void AnnotationAreaTest::RemoveAnnotationItem_Should_RemoveAnnotationItemFromScene()
{
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, 2));
	QPointF p1(10, 10);
	QPointF p2(20, 20);
	auto lineItem = new AnnotationLine(p1, properties);
	lineItem->addPoint(p2, false);
	MockDefaultParameters p;
	auto scalerMock = new MockDevicePixelRatioScaler();
	AnnotationArea annotationArea(&p.config, &p.settingsProvider, scalerMock, &p.zoomValueProvider, nullptr, nullptr);
	annotationArea.addAnnotationItem(lineItem);
	QCOMPARE(annotationArea.items().contains(lineItem), true);

	annotationArea.removeAnnotationItem(lineItem);

	QCOMPARE(annotationArea.items().contains(lineItem), false);
}

void AnnotationAreaTest::CanvasRect_Should_ReturnRectUnionOfAllItems_When_NoCanvasRectSet()
{
	QRectF backgroundImageBoundingRect(0,0,400,400);
	QPixmap pixmap(backgroundImageBoundingRect.size().toSize());
	pixmap.fill(QColor(Qt::green));
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, 2));
	QPointF p1(10, 10);
	QPointF p2(600, 600);
	auto lineItem = new AnnotationLine(p1, properties);
	lineItem->addPoint(p2, false);
	annotationArea.addAnnotationItem(lineItem);
	auto defaultCanvasRect = backgroundImageBoundingRect.united(lineItem->boundingRect().toRect());

	auto canvasRect = annotationArea.canvasRect();

	QCOMPARE(canvasRect, defaultCanvasRect);
}

void AnnotationAreaTest::CanvasRect_Should_ReturnUserDefinedRect_When_CanvasRectSet()
{
	QRect backgroundImageBoundingRect(0,0,400,400);
	QPixmap pixmap(backgroundImageBoundingRect.size());
	pixmap.fill(QColor(Qt::green));
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);
	auto properties = PropertiesPtr(new AnnotationProperties(Qt::red, 2));
	QPointF p1(10, 10);
	QPointF p2(600, 600);
	auto lineItem = new AnnotationLine(p1, properties);
	lineItem->addPoint(p2, false);
	annotationArea.addAnnotationItem(lineItem);
	auto userDefinedCanvasRect = QRectF(100, 100, 300, 300);
	annotationArea.setCanvasRect(userDefinedCanvasRect);

	auto canvasRect = annotationArea.canvasRect();

	QCOMPARE(canvasRect, userDefinedCanvasRect);
}

void AnnotationAreaTest::Crop_Should_CropPixmapAtDevicePixelPosition_When_PixmapHasDevicePixelRatio()
{
	auto pixmapRatio = 2.0;
	QImage image(400, 400, QImage::Format_ARGB32);
	image.fill(QColor(Qt::white));
	{
		QPainter painter(&image);
		painter.fillRect(QRect(0, 200, 200, 200), QColor(Qt::blue));
	}
	image.setDevicePixelRatio(pixmapRatio);
	auto pixmap = QPixmap::fromImage(image);
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);

	annotationArea.crop(QRectF(0, 100, 100, 100));

	auto backgroundImage = backgroundPixmapItem(&annotationArea);
	QVERIFY(backgroundImage != nullptr);
	QCOMPARE(backgroundImage->pixmap().devicePixelRatio(), pixmapRatio);
	QCOMPARE(backgroundImage->pixmap().toImage().pixelColor(100, 100), QColor(Qt::blue));
	QCOMPARE(annotationArea.sceneRect().size(), QSize(100, 100));
}

void AnnotationAreaTest::Crop_Should_NotScaleCropRect_When_PixmapHasNoDevicePixelRatio()
{
	QPixmap pixmap(QSize(400, 400));
	pixmap.fill(QColor(Qt::green));
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	scalerMock->setScaleFactor(2.0);
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);

	annotationArea.crop(QRectF(50, 50, 100, 100));

	auto backgroundImage = backgroundPixmapItem(&annotationArea);
	QVERIFY(backgroundImage != nullptr);
	QCOMPARE(backgroundImage->pixmap().size(), QSize(100, 100));
	QCOMPARE(annotationArea.sceneRect().size(), QSize(100, 100));
}

void AnnotationAreaTest::Cut_Should_CutPixmapAtDevicePixelPosition_When_PixmapHasDevicePixelRatio()
{
	auto pixmapRatio = 2.0;
	QImage image(400, 400, QImage::Format_ARGB32);
	image.fill(QColor(Qt::white));
	{
		QPainter painter(&image);
		painter.fillRect(QRect(100, 0, 100, 400), QColor(Qt::red));
	}
	image.setDevicePixelRatio(pixmapRatio);
	auto pixmap = QPixmap::fromImage(image);
	MockDefaultParameters parameters;
	auto scalerMock = new MockDevicePixelRatioScaler();
	auto itemClipboard = new AnnotationItemClipboard;
	AnnotationArea annotationArea(&parameters.config, &parameters.settingsProvider, scalerMock, &parameters.zoomValueProvider, itemClipboard, nullptr);
	annotationArea.loadImage(pixmap);

	annotationArea.cut(QRectF(50, 0, 50, 200));

	auto backgroundImage = backgroundPixmapItem(&annotationArea);
	QVERIFY(backgroundImage != nullptr);
	QCOMPARE(backgroundImage->pixmap().size(), QSize(300, 400));
	QCOMPARE(backgroundImage->pixmap().devicePixelRatio(), pixmapRatio);
	QCOMPARE(backgroundImage->pixmap().toImage().pixelColor(50, 200), QColor(Qt::white));
	QCOMPARE(backgroundImage->pixmap().toImage().pixelColor(250, 200), QColor(Qt::white));
	QCOMPARE(annotationArea.sceneRect().size(), QSize(150, 200));
}

TEST_MAIN(AnnotationAreaTest);
