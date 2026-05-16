#include "radiuseffectitem.h"
#include "radiuseffectitem_p.h"
#include "radiustexturenode.h"
#include <QDebug>

void RadiusEffectItemPrivate::maybeSetImplicitAntialiasing()
{
  bool implicitAA = (radius != 0);
  if (extraRadius.isAllocated() && !implicitAA) {
    implicitAA = extraRadius.value().topLeftRadius > 0.0
                 || extraRadius.value().topRightRadius > 0.0
                 || extraRadius.value().bottomLeftRadius > 0.0
                 || extraRadius.value().bottomRightRadius > 0.0;
  }
  setImplicitAntialiasing(implicitAA);
}

RadiusEffectItem::RadiusEffectItem(QQuickItem *parent)
    : QQuickItem(*(new RadiusEffectItemPrivate), parent)
{
  setFlag(ItemHasContents);
}

RadiusEffectItem::~RadiusEffectItem()
{
  Q_D(const RadiusEffectItem);

  if (d->sourceItem) {
    QQuickItemPrivate *sd = QQuickItemPrivate::get(d->sourceItem);
    sd->derefFromEffectItem(d->hideSource);
    if (window())
      sd->derefWindow();
  }
}

qreal RadiusEffectItem::radius() const
{
  Q_D(const RadiusEffectItem);

  return d->radius;
}

void RadiusEffectItem::setRadius(qreal radius)
{
  Q_D(RadiusEffectItem);

  if (d->radius == radius)
    return;

  d->radius = radius;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT radiusChanged();

  if (d->extraRadius.isAllocated()) {
    if (d->extraRadius->topLeftRadius < 0.)
      Q_EMIT topLeftRadiusChanged();
    if (d->extraRadius->topRightRadius < 0.)
      Q_EMIT topRightRadiusChanged();
    if (d->extraRadius->bottomLeftRadius < 0.)
      Q_EMIT bottomLeftRadiusChanged();
    if (d->extraRadius->bottomRightRadius < 0.)
      Q_EMIT bottomRightRadiusChanged();
  } else {
    Q_EMIT topLeftRadiusChanged();
    Q_EMIT topRightRadiusChanged();
    Q_EMIT bottomLeftRadiusChanged();
    Q_EMIT bottomRightRadiusChanged();
  }
}

qreal RadiusEffectItem::topLeftRadius() const
{
  Q_D(const RadiusEffectItem);

  if (d->extraRadius.isAllocated() && d->extraRadius->topLeftRadius >= 0.)
    return d->extraRadius.value().topLeftRadius;

  return d->radius;
}

void RadiusEffectItem::setTopLeftRadius(qreal radius)
{
  Q_D(RadiusEffectItem);

  if (d->extraRadius.value().topLeftRadius == radius)
    return;

  if (radius < 0) { // use the fact that radius < 0 resets the radius.
    qmlWarning(this) << "topLeftRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius.value().topLeftRadius = radius;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT topLeftRadiusChanged();
}

void RadiusEffectItem::resetTopLeftRadius()
{
  Q_D(RadiusEffectItem);

  if (!d->extraRadius.isAllocated())
    return;
  if (d->extraRadius.value().topLeftRadius < 0)
    return;

  d->extraRadius.value().topLeftRadius = -1.;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT topLeftRadiusChanged();
}

qreal RadiusEffectItem::topRightRadius() const
{
  Q_D(const RadiusEffectItem);

  if (d->extraRadius.isAllocated() && d->extraRadius->topRightRadius >= 0.)
    return d->extraRadius.value().topRightRadius;

  return d->radius;
}

void RadiusEffectItem::setTopRightRadius(qreal radius)
{
  Q_D(RadiusEffectItem);

  if (d->extraRadius.value().topRightRadius == radius)
    return;

  if (radius < 0) { // use the fact that radius < 0 resets the radius.
    qmlWarning(this) << "topRightRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius.value().topRightRadius = radius;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT topRightRadiusChanged();
}

void RadiusEffectItem::resetTopRightRadius()
{
  Q_D(RadiusEffectItem);

  if (!d->extraRadius.isAllocated())
    return;
  if (d->extraRadius.value().topRightRadius < 0)
    return;

  d->extraRadius.value().topRightRadius = -1.;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT topRightRadiusChanged();
}

qreal RadiusEffectItem::bottomLeftRadius() const
{
  Q_D(const RadiusEffectItem);

  if (d->extraRadius.isAllocated() && d->extraRadius->bottomLeftRadius >= 0.)
    return d->extraRadius.value().bottomLeftRadius;
  return d->radius;
}

void RadiusEffectItem::setBottomLeftRadius(qreal radius)
{
  Q_D(RadiusEffectItem);

  if (d->extraRadius.value().bottomLeftRadius == radius)
    return;

  if (radius < 0) { // use the fact that radius < 0 resets the radius.
    qmlWarning(this) << "bottomLeftRadius (" << radius << ") cannot be less than 0.";
    return;
  }

  d->extraRadius.value().bottomLeftRadius = radius;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT bottomLeftRadiusChanged();
}

void RadiusEffectItem::resetBottomLeftRadius()
{
  Q_D(RadiusEffectItem);

  if (!d->extraRadius.isAllocated())
    return;
  if (d->extraRadius.value().bottomLeftRadius < 0)
    return;

  d->extraRadius.value().bottomLeftRadius = -1.;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT bottomLeftRadiusChanged();
}

qreal RadiusEffectItem::bottomRightRadius() const
{
  Q_D(const RadiusEffectItem);

  if (d->extraRadius.isAllocated() && d->extraRadius->bottomRightRadius >= 0.)
    return d->extraRadius.value().bottomRightRadius;
  return d->radius;
}

void RadiusEffectItem::setBottomRightRadius(qreal radius)
{
  Q_D(RadiusEffectItem);

  if (d->extraRadius.value().bottomRightRadius == radius)
    return;

  if (radius < 0) { // use the fact that radius < 0 resets the radius.
    qmlWarning(this) << "bottomRightRadius (" << radius << ") cannot be less than 0.";
    return;
  }

  d->extraRadius.value().bottomRightRadius = radius;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT bottomRightRadiusChanged();
}

void RadiusEffectItem::resetBottomRightRadius()
{
  Q_D(RadiusEffectItem);

  if (!d->extraRadius.isAllocated())
    return;
  if (d->extraRadius.value().bottomRightRadius < 0)
    return;

  d->extraRadius.value().bottomRightRadius = -1.;
  d->maybeSetImplicitAntialiasing();

  update();
  Q_EMIT bottomRightRadiusChanged();
}

QQuickItem *RadiusEffectItem::sourceItem() const
{
  Q_D(const RadiusEffectItem);

  return d->sourceItem;
}

void RadiusEffectItem::setSourceItem(QQuickItem *item)
{
  Q_D(RadiusEffectItem);

  if (item == d->sourceItem)
    return;

  if (d->sourceItem) {
    QQuickItemPrivate *sourceItemPrivate = QQuickItemPrivate::get(d->sourceItem);
    sourceItemPrivate->derefFromEffectItem(d->hideSource);
    disconnect(d->sourceItem,
               SIGNAL(destroyed(QObject *)),
               this,
               SLOT(sourceItemDestroyed(QObject *)));

    if (window())
      sourceItemPrivate->derefWindow();
  }

  d->sourceItem = item;

  if (d->sourceItem) {
    if (window() == d->sourceItem->window() || (window() == nullptr && d->sourceItem->window())
        || (d->sourceItem->window() == nullptr && window())) {
      QQuickItemPrivate *sourceItemPrivate = QQuickItemPrivate::get(d->sourceItem);
      if (window())
        sourceItemPrivate->refWindow(window());
      else if (d->sourceItem->window())
        sourceItemPrivate->refWindow(d->sourceItem->window());
      sourceItemPrivate->refFromEffectItem(d->hideSource);
      connect(d->sourceItem,
              SIGNAL(destroyed(QObject*)),
              this,
              SLOT(sourceItemDestroyed(QObject*)));
    } else {
      qWarning() << "TRadiusEffect: sourceItem and TRadiusEffect must both be "
                                   "children of the "
                                   "same window.";
      d->sourceItem = nullptr;
    }
  }
  update();
  Q_EMIT sourceItemChanged();
}

void RadiusEffectItem::sourceItemDestroyed([[maybe_unused]] QObject *item)
{
  Q_D(RadiusEffectItem);

  Q_ASSERT(item == d->sourceItem);
  d->sourceItem = nullptr;
  update();
  Q_EMIT sourceItemChanged();
}

bool RadiusEffectItem::hideSource() const
{
  Q_D(const RadiusEffectItem);

  return d->hideSource;
}

void RadiusEffectItem::setHideSource(bool hide)
{
  Q_D(RadiusEffectItem);

  if (hide == d->hideSource)
    return;

  if (d->sourceItem) {
    QQuickItemPrivate::get(d->sourceItem)->refFromEffectItem(hide);
    QQuickItemPrivate::get(d->sourceItem)->derefFromEffectItem(d->hideSource);
  }
  d->hideSource = hide;
  Q_EMIT hideSourceChanged();
}

QPointF RadiusEffectItem::sourceOffset() const
{
  Q_D(const RadiusEffectItem);
  return d->sourceOffset;
}

void RadiusEffectItem::setSourceOffset(const QPointF &offset)
{
  Q_D(RadiusEffectItem);
  if (d->sourceOffset == offset)
    return;
  d->sourceOffset = offset;
  update();
  Q_EMIT sourceOffsetChanged();
}

qreal RadiusEffectItem::sourceWidthScale() const
{
  Q_D(const RadiusEffectItem);
  return d->sourceWidthScale;
}

void RadiusEffectItem::setSourceWidthScale(qreal scale)
{
  Q_D(RadiusEffectItem);
  if (qFuzzyCompare(d->sourceWidthScale, scale))
    return;
  d->sourceWidthScale = scale;
  update();
  Q_EMIT sourceWidthScaleChanged();
}

qreal RadiusEffectItem::sourceHeightScale() const
{
  Q_D(const RadiusEffectItem);
  return d->sourceHeightScale;
}

void RadiusEffectItem::setSourceHeightScale(qreal scale)
{
  Q_D(RadiusEffectItem);
  if (qFuzzyCompare(d->sourceHeightScale, scale))
    return;
  d->sourceHeightScale = scale;
  update();
  Q_EMIT sourceHeightScaleChanged();
}

QRectF RadiusEffectItem::renderRect() const
{
  Q_D(const RadiusEffectItem);
  return d->renderRect;
}

void RadiusEffectItem::setRenderRect(const QRectF &rect)
{
  Q_D(RadiusEffectItem);
  if (d->renderRect == rect)
    return;
  d->renderRect = rect;
  update();
  Q_EMIT renderRectChanged();
}

void RadiusEffectItem::resetRenderRect()
{
  Q_D(RadiusEffectItem);
  if (d->renderRect.isNull())
    return;
  d->renderRect = QRectF();
  update();
  Q_EMIT renderRectChanged();
}

QSGNode *RadiusEffectItem::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
  Q_D(RadiusEffectItem);

  if (Q_UNLIKELY(!d->sourceItem || d->sourceItem->width() <= 0 || d->sourceItem->height() <= 0)) {
    delete oldNode;
    return nullptr;
  }

  if (Q_UNLIKELY(width() <= 0 || height() <= 0)) {
    delete oldNode;
    return nullptr;
  }

  if (Q_UNLIKELY(!d->sourceItem->textureProvider())) {
    delete oldNode;
    return nullptr;
  }

  auto sgRendererInterface = d->window->rendererInterface();
  if (sgRendererInterface
      && sgRendererInterface->graphicsApi() == QSGRendererInterface::Software) {
    // TODO: Software is not currently supported
    return nullptr;
  } else {
    RadiusTextureProviderNode *node = static_cast<RadiusTextureProviderNode *>(oldNode);
    if (Q_LIKELY(!node)) {
      node = new RadiusTextureProviderNode;
    }
    node->setTextureProvider(d->sourceItem->textureProvider());
    node->setRect(d->renderRect.isNull() ? boundingRect() : d->renderRect);
    node->setSourceOffset(d->sourceOffset);
    node->setSourceSizeScale(d->sourceWidthScale, d->sourceHeightScale);
    node->setRadius(d->radius);
    if (Q_LIKELY(d->extraRadius.isAllocated())) {
      node->setTopLeftRadius(d->extraRadius.value().topLeftRadius);
      node->setTopRightRadius(d->extraRadius.value().topRightRadius);
      node->setBottomLeftRadius(d->extraRadius.value().bottomLeftRadius);
      node->setBottomRightRadius(d->extraRadius.value().bottomRightRadius);
    }

    return node;
  }
}

void RadiusEffectItem::itemChange(ItemChange change, const ItemChangeData &value)
{
  Q_D(RadiusEffectItem);

  if (change == QQuickItem::ItemSceneChange && d->sourceItem) {
    if (value.window)
      QQuickItemPrivate::get(d->sourceItem)->refWindow(value.window);
    else
      QQuickItemPrivate::get(d->sourceItem)->derefWindow();
  }

  QQuickItem::itemChange(change, value);
}

RadiusEffectItem::RadiusEffectItem(RadiusEffectItemPrivate &dd, QQuickItem *parent)
    : QQuickItem(dd, parent)
{
}
