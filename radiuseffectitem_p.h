#pragma once

#include "radiuseffectitem.h"

#include <private/qquickitem_p.h>

#include <QRectF>
#include <QSGTextureProvider>

class Q_DECL_HIDDEN RadiusEffectItemPrivate : public QQuickItemPrivate
{
    Q_DECLARE_PUBLIC(RadiusEffectItem)

public:
    struct ExtraData
    {
        ExtraData()
            : topLeftRadius(-1.)
            , topRightRadius(-1.)
            , bottomLeftRadius(-1.)
            , bottomRightRadius(-1.)
        {
        }

        qreal topLeftRadius;
        qreal topRightRadius;
        qreal bottomLeftRadius;
        qreal bottomRightRadius;
    };

    RadiusEffectItemPrivate()
        : sourceItem(nullptr)
        , hideSource(false)
        , radius(0)
        , sourceOffset(0, 0)
        , sourceWidthScale(1.0)
        , sourceHeightScale(1.0)
    {
    }

    ~RadiusEffectItemPrivate() override = default;
    void maybeSetImplicitAntialiasing();

    QQuickItem *sourceItem;
    uint hideSource : 1;
    QLazilyAllocated<ExtraData> extraRadius;
    qreal radius;
    QPointF sourceOffset;
    qreal sourceWidthScale;
    qreal sourceHeightScale;
    QRectF renderRect; // empty = use boundingRect()
};
