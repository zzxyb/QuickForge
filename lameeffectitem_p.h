#pragma once

#include "lameeffectitem.h"

#include <private/qquickitem_p.h>

class Q_DECL_HIDDEN LameEffectItemPrivate : public QQuickItemPrivate
{
  Q_DECLARE_PUBLIC(LameEffectItem)

public:
  QQuickItem *sourceItem = nullptr;
  uint hideSource : 1 = false;
  qreal lameN = 4.0;
  qreal lameA = 0.5;
  qreal lameB = 0.5;
  qreal lameSmooth = 1.0;
  QPointF sourceOffset = QPointF(0.0, 0.0);
  qreal sourceWidthScale = 1.0;
  qreal sourceHeightScale = 1.0;
  QRectF renderRect;
};
