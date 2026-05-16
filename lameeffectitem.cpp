#include "lameeffectitem.h"
#include "lameeffectitem_p.h"
#include "lametexturenode.h"

#include <QSGRendererInterface>

LameEffectItem::LameEffectItem(QQuickItem *parent)
    : QQuickItem(*(new LameEffectItemPrivate), parent)
{
  setFlag(ItemHasContents);
}

LameEffectItem::~LameEffectItem()
{
  Q_D(const LameEffectItem);
  if (d->sourceItem) {
    QQuickItemPrivate *sourcePrivate = QQuickItemPrivate::get(d->sourceItem);
    sourcePrivate->derefFromEffectItem(d->hideSource);
    if (window())
      sourcePrivate->derefWindow();
  }
}

qreal LameEffectItem::lameN() const
{
  Q_D(const LameEffectItem);
  return d->lameN;
}

void LameEffectItem::setLameN(qreal n)
{
  Q_D(LameEffectItem);
  if (d->lameN == n)
    return;
  d->lameN = n;
  update();
  Q_EMIT lameNChanged();
}

qreal LameEffectItem::lameA() const
{
  Q_D(const LameEffectItem);
  return d->lameA;
}

void LameEffectItem::setLameA(qreal a)
{
  Q_D(LameEffectItem);
  if (d->lameA == a)
    return;
  d->lameA = a;
  update();
  Q_EMIT lameAChanged();
}

qreal LameEffectItem::lameB() const
{
  Q_D(const LameEffectItem);
  return d->lameB;
}

void LameEffectItem::setLameB(qreal b)
{
  Q_D(LameEffectItem);
  if (d->lameB == b)
    return;
  d->lameB = b;
  update();
  Q_EMIT lameBChanged();
}

qreal LameEffectItem::lameSmooth() const
{
  Q_D(const LameEffectItem);
  return d->lameSmooth;
}

void LameEffectItem::setLameSmooth(qreal smooth)
{
  Q_D(LameEffectItem);
  if (d->lameSmooth == smooth)
    return;
  d->lameSmooth = smooth;
  update();
  Q_EMIT lameSmoothChanged();
}

QQuickItem *LameEffectItem::sourceItem() const
{
  Q_D(const LameEffectItem);
  return d->sourceItem;
}

void LameEffectItem::setSourceItem(QQuickItem *item)
{
  Q_D(LameEffectItem);
  if (item == d->sourceItem)
    return;

  if (d->sourceItem) {
    QQuickItemPrivate *sourcePrivate = QQuickItemPrivate::get(d->sourceItem);
    sourcePrivate->derefFromEffectItem(d->hideSource);
    disconnect(d->sourceItem, SIGNAL(destroyed(QObject*)), this, SLOT(sourceItemDestroyed(QObject*)));
    if (window())
      sourcePrivate->derefWindow();
  }

  d->sourceItem = item;

  if (d->sourceItem) {
    if (window() == d->sourceItem->window() || (window() == nullptr && d->sourceItem->window())
        || (d->sourceItem->window() == nullptr && window())) {
      QQuickItemPrivate *sourcePrivate = QQuickItemPrivate::get(d->sourceItem);
      if (window())
        sourcePrivate->refWindow(window());
      else if (d->sourceItem->window())
        sourcePrivate->refWindow(d->sourceItem->window());
      sourcePrivate->refFromEffectItem(d->hideSource);
      connect(d->sourceItem, SIGNAL(destroyed(QObject*)), this, SLOT(sourceItemDestroyed(QObject*)));
    } else {
      qWarning() << "LameEffect: sourceItem and LameEffect must both be children of the same window.";
      d->sourceItem = nullptr;
    }
  }

  update();
  Q_EMIT sourceItemChanged();
}

void LameEffectItem::sourceItemDestroyed(QObject *item)
{
  Q_D(LameEffectItem);
  Q_ASSERT(item == d->sourceItem);
  d->sourceItem = nullptr;
  update();
  Q_EMIT sourceItemChanged();
}

bool LameEffectItem::hideSource() const
{
  Q_D(const LameEffectItem);
  return d->hideSource;
}

void LameEffectItem::setHideSource(bool hide)
{
  Q_D(LameEffectItem);
  if (hide == d->hideSource)
    return;

  if (d->sourceItem) {
    QQuickItemPrivate::get(d->sourceItem)->refFromEffectItem(hide);
    QQuickItemPrivate::get(d->sourceItem)->derefFromEffectItem(d->hideSource);
  }
  d->hideSource = hide;
  Q_EMIT hideSourceChanged();
}

QPointF LameEffectItem::sourceOffset() const
{
  Q_D(const LameEffectItem);
  return d->sourceOffset;
}

void LameEffectItem::setSourceOffset(const QPointF &offset)
{
  Q_D(LameEffectItem);
  if (d->sourceOffset == offset)
    return;
  d->sourceOffset = offset;
  update();
  Q_EMIT sourceOffsetChanged();
}

qreal LameEffectItem::sourceWidthScale() const
{
  Q_D(const LameEffectItem);
  return d->sourceWidthScale;
}

void LameEffectItem::setSourceWidthScale(qreal scale)
{
  Q_D(LameEffectItem);
  if (qFuzzyCompare(d->sourceWidthScale, scale))
    return;
  d->sourceWidthScale = scale;
  update();
  Q_EMIT sourceWidthScaleChanged();
}

qreal LameEffectItem::sourceHeightScale() const
{
  Q_D(const LameEffectItem);
  return d->sourceHeightScale;
}

void LameEffectItem::setSourceHeightScale(qreal scale)
{
  Q_D(LameEffectItem);
  if (qFuzzyCompare(d->sourceHeightScale, scale))
    return;
  d->sourceHeightScale = scale;
  update();
  Q_EMIT sourceHeightScaleChanged();
}

QRectF LameEffectItem::renderRect() const
{
  Q_D(const LameEffectItem);
  return d->renderRect;
}

void LameEffectItem::setRenderRect(const QRectF &rect)
{
  Q_D(LameEffectItem);
  if (d->renderRect == rect)
    return;
  d->renderRect = rect;
  update();
  Q_EMIT renderRectChanged();
}

void LameEffectItem::resetRenderRect()
{
  Q_D(LameEffectItem);
  if (d->renderRect.isNull())
    return;
  d->renderRect = QRectF();
  update();
  Q_EMIT renderRectChanged();
}

QSGNode *LameEffectItem::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
  Q_D(LameEffectItem);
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
    delete oldNode;
    return nullptr;
  }

  auto *node = static_cast<LameTextureProviderNode *>(oldNode);
  if (!node)
    node = new LameTextureProviderNode;

  node->setTextureProvider(d->sourceItem->textureProvider());
  node->setRect(d->renderRect.isNull() ? boundingRect() : d->renderRect);
  node->setSourceOffset(d->sourceOffset);
  node->setSourceSizeScale(d->sourceWidthScale, d->sourceHeightScale);
  node->setLameN(d->lameN);
  node->setLameA(d->lameA);
  node->setLameB(d->lameB);
  node->setLameSmooth(d->lameSmooth);
  return node;
}

void LameEffectItem::itemChange(ItemChange change, const ItemChangeData &value)
{
  Q_D(LameEffectItem);
  if (change == QQuickItem::ItemSceneChange && d->sourceItem) {
    if (value.window)
      QQuickItemPrivate::get(d->sourceItem)->refWindow(value.window);
    else
      QQuickItemPrivate::get(d->sourceItem)->derefWindow();
  }

  QQuickItem::itemChange(change, value);
}
