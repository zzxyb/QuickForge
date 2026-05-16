#include "radiusimageitem.h"

#include "radiustexturenode.h"

#include <private/qquickimagebase_p_p.h>
#include <private/qquickpixmap_p.h>

#include <QQuickTextureFactory>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QSGTexture>
#include <QtQml/qqmlinfo.h>

class RadiusImageItemPrivate : public QQuickImageBasePrivate
{
  Q_DECLARE_PUBLIC(RadiusImageItem)

public:
  struct ExtraData
  {
    qreal topLeftRadius = -1.0;
    qreal topRightRadius = -1.0;
    qreal bottomLeftRadius = -1.0;
    qreal bottomRightRadius = -1.0;
  };

  void maybeSetImplicitAntialiasing();
  void updatePaintedGeometry(const QSizeF &sourceSize, const QSizeF &itemSize);
  qreal effectiveRadius(qreal perCornerRadius) const;

  RadiusImageItem::FillMode fillMode = RadiusImageItem::Stretch;
  QLazilyAllocated<ExtraData> extraRadius;
  qreal radius = 0.0;
  qreal paintedWidth = 0.0;
  qreal paintedHeight = 0.0;
  bool pixmapChanged = true;
};

class RadiusImageTextureNode : public RadiusTextureNode
{
public:
  RadiusImageTextureNode()
  {
    setOwnsTexture(true);
  }
};

void RadiusImageItemPrivate::maybeSetImplicitAntialiasing()
{
  bool implicitAA = radius != 0.0;
  if (extraRadius.isAllocated() && !implicitAA) {
    implicitAA = extraRadius->topLeftRadius > 0.0
                 || extraRadius->topRightRadius > 0.0
                 || extraRadius->bottomLeftRadius > 0.0
                 || extraRadius->bottomRightRadius > 0.0;
  }
  setImplicitAntialiasing(implicitAA);
}

void RadiusImageItemPrivate::updatePaintedGeometry(const QSizeF &sourceSize, const QSizeF &itemSize)
{
  Q_Q(RadiusImageItem);

  QSizeF paintedSize;
  if (sourceSize.isEmpty() || itemSize.isEmpty()) {
    paintedSize = QSizeF();
  } else if (fillMode == RadiusImageItem::PreserveAspectFit) {
    paintedSize = sourceSize;
    paintedSize.scale(itemSize, Qt::KeepAspectRatio);
  } else {
    paintedSize = itemSize;
  }

  if (qFuzzyCompare(paintedWidth, paintedSize.width())
      && qFuzzyCompare(paintedHeight, paintedSize.height())) {
    return;
  }

  paintedWidth = paintedSize.width();
  paintedHeight = paintedSize.height();
  Q_EMIT q->paintedGeometryChanged();
}

qreal RadiusImageItemPrivate::effectiveRadius(qreal perCornerRadius) const
{
  return perCornerRadius >= 0.0 ? perCornerRadius : radius;
}

RadiusImageItem::RadiusImageItem(QQuickItem *parent)
    : QQuickImageBase(*(new RadiusImageItemPrivate), parent)
{
  setFlag(ItemHasContents);
}

RadiusImageItem::~RadiusImageItem() = default;

RadiusImageItem::FillMode RadiusImageItem::fillMode() const
{
  Q_D(const RadiusImageItem);
  return d->fillMode;
}

void RadiusImageItem::setFillMode(FillMode mode)
{
  Q_D(RadiusImageItem);
  if (d->fillMode == mode) {
    return;
  }

  d->fillMode = mode;
  d->updatePaintedGeometry(d->currentPix->implicitSize(), QSizeF(width(), height()));
  update();
  Q_EMIT fillModeChanged();
}

qreal RadiusImageItem::paintedWidth() const
{
  Q_D(const RadiusImageItem);
  return d->paintedWidth;
}

qreal RadiusImageItem::paintedHeight() const
{
  Q_D(const RadiusImageItem);
  return d->paintedHeight;
}

qreal RadiusImageItem::radius() const
{
  Q_D(const RadiusImageItem);
  return d->radius;
}

void RadiusImageItem::setRadius(qreal radius)
{
  Q_D(RadiusImageItem);
  if (d->radius == radius) {
    return;
  }

  d->radius = radius;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT radiusChanged();

  if (d->extraRadius.isAllocated()) {
    if (d->extraRadius->topLeftRadius < 0.0)
      Q_EMIT topLeftRadiusChanged();
    if (d->extraRadius->topRightRadius < 0.0)
      Q_EMIT topRightRadiusChanged();
    if (d->extraRadius->bottomLeftRadius < 0.0)
      Q_EMIT bottomLeftRadiusChanged();
    if (d->extraRadius->bottomRightRadius < 0.0)
      Q_EMIT bottomRightRadiusChanged();
  } else {
    Q_EMIT topLeftRadiusChanged();
    Q_EMIT topRightRadiusChanged();
    Q_EMIT bottomLeftRadiusChanged();
    Q_EMIT bottomRightRadiusChanged();
  }
}

qreal RadiusImageItem::topLeftRadius() const
{
  Q_D(const RadiusImageItem);
  return d->extraRadius.isAllocated() ? d->effectiveRadius(d->extraRadius->topLeftRadius) : d->radius;
}

void RadiusImageItem::setTopLeftRadius(qreal radius)
{
  Q_D(RadiusImageItem);
  if (d->extraRadius.value().topLeftRadius == radius) {
    return;
  }
  if (radius < 0.0) {
    qmlWarning(this) << "topLeftRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius->topLeftRadius = radius;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT topLeftRadiusChanged();
}

void RadiusImageItem::resetTopLeftRadius()
{
  Q_D(RadiusImageItem);
  if (!d->extraRadius.isAllocated() || d->extraRadius->topLeftRadius < 0.0) {
    return;
  }
  d->extraRadius->topLeftRadius = -1.0;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT topLeftRadiusChanged();
}

qreal RadiusImageItem::topRightRadius() const
{
  Q_D(const RadiusImageItem);
  return d->extraRadius.isAllocated() ? d->effectiveRadius(d->extraRadius->topRightRadius) : d->radius;
}

void RadiusImageItem::setTopRightRadius(qreal radius)
{
  Q_D(RadiusImageItem);
  if (d->extraRadius.value().topRightRadius == radius) {
    return;
  }
  if (radius < 0.0) {
    qmlWarning(this) << "topRightRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius->topRightRadius = radius;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT topRightRadiusChanged();
}

void RadiusImageItem::resetTopRightRadius()
{
  Q_D(RadiusImageItem);
  if (!d->extraRadius.isAllocated() || d->extraRadius->topRightRadius < 0.0) {
    return;
  }
  d->extraRadius->topRightRadius = -1.0;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT topRightRadiusChanged();
}

qreal RadiusImageItem::bottomLeftRadius() const
{
  Q_D(const RadiusImageItem);
  return d->extraRadius.isAllocated() ? d->effectiveRadius(d->extraRadius->bottomLeftRadius) : d->radius;
}

void RadiusImageItem::setBottomLeftRadius(qreal radius)
{
  Q_D(RadiusImageItem);
  if (d->extraRadius.value().bottomLeftRadius == radius) {
    return;
  }
  if (radius < 0.0) {
    qmlWarning(this) << "bottomLeftRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius->bottomLeftRadius = radius;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT bottomLeftRadiusChanged();
}

void RadiusImageItem::resetBottomLeftRadius()
{
  Q_D(RadiusImageItem);
  if (!d->extraRadius.isAllocated() || d->extraRadius->bottomLeftRadius < 0.0) {
    return;
  }
  d->extraRadius->bottomLeftRadius = -1.0;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT bottomLeftRadiusChanged();
}

qreal RadiusImageItem::bottomRightRadius() const
{
  Q_D(const RadiusImageItem);
  return d->extraRadius.isAllocated() ? d->effectiveRadius(d->extraRadius->bottomRightRadius) : d->radius;
}

void RadiusImageItem::setBottomRightRadius(qreal radius)
{
  Q_D(RadiusImageItem);
  if (d->extraRadius.value().bottomRightRadius == radius) {
    return;
  }
  if (radius < 0.0) {
    qmlWarning(this) << "bottomRightRadius (" << radius << ") cannot be less than 0.";
    return;
  }
  d->extraRadius->bottomRightRadius = radius;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT bottomRightRadiusChanged();
}

void RadiusImageItem::resetBottomRightRadius()
{
  Q_D(RadiusImageItem);
  if (!d->extraRadius.isAllocated() || d->extraRadius->bottomRightRadius < 0.0) {
    return;
  }
  d->extraRadius->bottomRightRadius = -1.0;
  d->maybeSetImplicitAntialiasing();
  update();
  Q_EMIT bottomRightRadiusChanged();
}

void RadiusImageItem::load()
{
  Q_D(RadiusImageItem);
  if (d->url.isEmpty()) {
    loadEmptyUrl();
    return;
  }

  loadPixmap(d->url, LoadPixmapOptions(HandleDPR) | UseProviderOptions);
}

void RadiusImageItem::pixmapChange()
{
  Q_D(RadiusImageItem);
  d->pixmapChanged = true;
  const QSize implicitSize = d->currentPix->implicitSize();
  setImplicitSize(implicitSize.width(), implicitSize.height());
  d->updatePaintedGeometry(implicitSize, QSizeF(width(), height()));
  update();
}

void RadiusImageItem::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
  Q_D(RadiusImageItem);
  QQuickImageBase::geometryChange(newGeometry, oldGeometry);
  d->updatePaintedGeometry(d->currentPix->implicitSize(), newGeometry.size());
}

QSGNode *RadiusImageItem::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
  Q_D(RadiusImageItem);

  if (Q_UNLIKELY(width() <= 0.0 || height() <= 0.0 || !d->currentPix->isReady())) {
    delete oldNode;
    return nullptr;
  }

  QQuickWindow *quickWindow = window();
  if (Q_UNLIKELY(!quickWindow)) {
    delete oldNode;
    return nullptr;
  }

  auto sgRendererInterface = quickWindow->rendererInterface();
  if (sgRendererInterface
      && sgRendererInterface->graphicsApi() == QSGRendererInterface::Software) {
    delete oldNode;
    return nullptr;
  }

  QQuickTextureFactory *factory = d->currentPix->textureFactory();
  if (Q_UNLIKELY(!factory)) {
    delete oldNode;
    return nullptr;
  }

  RadiusImageTextureNode *node = static_cast<RadiusImageTextureNode *>(oldNode);
  if (!node) {
    node = new RadiusImageTextureNode;
    d->pixmapChanged = true;
  }

  if (d->pixmapChanged) {
    QSGTexture *texture = factory->createTexture(quickWindow);
    if (!texture) {
      delete node;
      return nullptr;
    }
    node->setTexture(texture);
    d->pixmapChanged = false;
  }

  QSGTexture *texture = node->texture();
  if (!texture) {
    delete node;
    return nullptr;
  }

  QRectF targetRect = boundingRect();
  QRectF sourceRect(QPointF(0.0, 0.0), QSizeF(texture->textureSize()));
  const QSizeF textureSize = sourceRect.size();
  const QSizeF itemSize(width(), height());

  if (d->fillMode == PreserveAspectFit && !textureSize.isEmpty()) {
    QSizeF paintedSize = textureSize;
    paintedSize.scale(itemSize, Qt::KeepAspectRatio);
    targetRect = QRectF((width() - paintedSize.width()) / 2.0,
                        (height() - paintedSize.height()) / 2.0,
                        paintedSize.width(),
                        paintedSize.height());
  } else if (d->fillMode == PreserveAspectCrop && !textureSize.isEmpty()) {
    const qreal itemAspect = width() / height();
    const qreal textureAspect = textureSize.width() / textureSize.height();
    if (textureAspect > itemAspect) {
      const qreal cropWidth = textureSize.height() * itemAspect;
      sourceRect.setX((textureSize.width() - cropWidth) / 2.0);
      sourceRect.setWidth(cropWidth);
    } else if (textureAspect < itemAspect) {
      const qreal cropHeight = textureSize.width() / itemAspect;
      sourceRect.setY((textureSize.height() - cropHeight) / 2.0);
      sourceRect.setHeight(cropHeight);
    }
  }

  QSGSimpleTextureNode::TextureCoordinatesTransformMode transform = QSGSimpleTextureNode::NoTransform;
  if (mirror())
    transform |= QSGSimpleTextureNode::MirrorHorizontally;
  if (mirrorVertically())
    transform |= QSGSimpleTextureNode::MirrorVertically;

  node->setFiltering(smooth() ? QSGTexture::Linear : QSGTexture::Nearest);
  node->setTextureCoordinatesTransform(transform);
  node->setRect(targetRect);
  node->setSourceRect(sourceRect);
  node->setRadius(d->radius);
  if (d->extraRadius.isAllocated()) {
    node->setTopLeftRadius(d->extraRadius->topLeftRadius);
    node->setTopRightRadius(d->extraRadius->topRightRadius);
    node->setBottomLeftRadius(d->extraRadius->bottomLeftRadius);
    node->setBottomRightRadius(d->extraRadius->bottomRightRadius);
  }

  d->updatePaintedGeometry(textureSize, itemSize);
  return node;
}
