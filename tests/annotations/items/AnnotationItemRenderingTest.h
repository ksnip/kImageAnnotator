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

#ifndef KIMAGEANNOTATOR_ANNOTATIONITEMRENDERINGTEST_H
#define KIMAGEANNOTATOR_ANNOTATIONITEMRENDERINGTEST_H

#include <QtTest>

class AnnotationItemRenderingTest : public QObject
{
Q_OBJECT

private slots:
	void TestPaint_Should_DrawFullStrokeOfLine_When_ShadowDisabled_data();
	void TestPaint_Should_DrawFullStrokeOfLine_When_ShadowDisabled();
	void TestPaint_Should_DrawAllSidesOfRect_When_ShadowDisabled_data();
	void TestPaint_Should_DrawAllSidesOfRect_When_ShadowDisabled();
};

#endif // KIMAGEANNOTATOR_ANNOTATIONITEMRENDERINGTEST_H
