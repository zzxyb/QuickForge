#include "lameimageitem.h"

#include "lametexturenode.h"

#include <private/qquickimagebase_p_p.h>
#include <private/qquickpixmap_p.h>

#include <QQuickTextureFactory>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QSGTexture>

class LameImageItemPrivate : public QQuickImageBasePrivate
{
  Q_DECLARE_PUBLIC(LameImageItem)

public:
  LameImageItem::FillMode fillMode = LameImageItem::Stretch;
  qreal lameN = 4.0;
  qreal lameA = 0.5;
  qreal lameB = 0.5;
  qreal lameSmooth = 1.0;
  bool pixmapChanged = true;
};

class LameImageTextureNode : public LameTextureNode
{
public:
  LameImageTextureNode()
  {
    setOwnsTexture(true);
  }
};

LameImageItem::LameImageItem(QQuickItem *parent)
    : QQuickImageBase(*(new LameImageItemPrivate), parent)
{
  setFlag(ItemHasContents);
}

LameImageItem::~LameImageItem() = default;

LameImageItem::FillMode LameImageItem::fillMode() const
{
  Q_D(const LameImageItem);
  return d->fillMode;
}

void LameImageItem::setFillMode(FillMode mode)
{
  Q_D(LameImageItem);
  if (d->fillMode == mode)
    return;

  d->fillMode = mode;
  update();
  Q_EMIT fillModeChanged();
}

qreal LameImageItem::lameN() const
{
  Q_D(const LameImageItem);
  return d->lameN;
}

void LameImageItem::setLameN(qreal n)
{
  Q_D(LameImageItem);
  if (d->lameN == n)
    return;

  d->lameN = n;
  update();
  Q_EMIT lameNChanged();
}

qreal LameImageItem::lameA() const
{
  Q_D(const LameImageItem);
  return d->lameA;
}

void LameImageItem::setLameA(qreal a)
{
  Q_D(LameImageItem);
  if (d->lameA == a)
    return;

  d->lameA = a;
  update();
  Q_EMIT lameAChanged();
}

qreal LameImageItem::lameB() const
{
  Q_D(const LameImageItem);
  return d->lameB;
}

void LameImageItem::setLameB(qreal b)
{
  Q_D(LameImageItem);
  if (d->lameB == b)
    return;

  d->lameB = b;
  update();
  Q_EMIT lameBChanged();
}

qreal LameImageItem::lameSmooth() const
{
  Q_D(const LameImageItem);
  return d->lameSmooth;
}

void LameImageItem::setLameSmooth(qreal smooth)
{
  Q_D(LameImageItem);
  if (d->lameSmooth == smooth)
    return;

  d->lameSmooth = smooth;
  update();
  Q_EMIT lameSmoothChanged();
}

void LameImageItem::load()
{
  Q_D(LameImageItem);
  if (d->url.isEmpty()) {
    loadEmptyUrl();
    return;
  }

  loadPixmap(d->url, LoadPixmapOptions(HandleDPR) | UseProviderOptions);
}

void LameImageItem::pixmapChange()
{
  Q_D(LameImageItem);
  d->pixmapChanged = true;
  const QSize implicitSize = d->currentPix->implicitSize();
  setImplicitSize(implicitSize.width(), implicitSize.height());
  update();
}

QSGNode *LameImageItem::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
  Q_D(LameImageItem);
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

  auto *node = static_cast<LameImageTextureNode *>(oldNode);
  if (!node) {
    node = new LameImageTextureNode;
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
  node->setLameN(d->lameN);
  node->setLameA(d->lameA);
  node->setLameB(d->lameB);
  node->setLameSmooth(d->lameSmooth);

  return node;
}
