/*
 * Copyright (C) 2018 Damir Porobic <damir.porobic@gmx.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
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

#include "NoEffect.h"

namespace kImageAnnotator {

QRectF NoEffect::boundingRectFor(const QRectF &rect) const
{
	// Items with odd width are painted up to one pixel outside of their bounding rect,
	// without the padding the effect would cut off that part.
	return rect.adjusted(-1, -1, 1, 1);
}

void NoEffect::draw(QPainter *painter)
{
	QPoint offset;
	const auto pixmap = sourcePixmap(Qt::LogicalCoordinates, &offset);
	painter->drawPixmap(offset, pixmap);
}

} // namespace kImageAnnotator
