#include "lametexturenode.h"

struct LameTexturedPoint2D
{
  float x;
  float y;
  float tx;
  float ty;
  float lx;
  float ly;
};

static const QSGGeometry::AttributeSet &lameTexturedPoint2DAttributes()
{
  static QSGGeometry::Attribute attributes[] = {
      QSGGeometry::Attribute::create(0, 2, QSGGeometry::FloatType, true),
      QSGGeometry::Attribute::create(1, 2, QSGGeometry::FloatType, false),
      QSGGeometry::Attribute::create(2, 2, QSGGeometry::FloatType, false),
  };
  static QSGGeometry::AttributeSet set = { 3, sizeof(LameTexturedPoint2D), attributes };
  return set;
}

static void updateLameTextureGeometry(QSGGeometry *geometry,
                                      QSGTexture *texture,
                                      const QRectF &rect,
                                      QRectF sourceRect,
                                      QSGSimpleTextureNode::TextureCoordinatesTransformMode texCoordMode)
{
  if (!texture)
    return;

  if (!sourceRect.width() || !sourceRect.height()) {
    const QSize textureSize = texture->textureSize();
    sourceRect = QRectF(0, 0, textureSize.width(), textureSize.height());
  }

  if (texCoordMode.testFlag(QSGSimpleTextureNode::MirrorHorizontally)) {
    const float left = sourceRect.left();
    sourceRect.setLeft(sourceRect.right());
    sourceRect.setRight(left);
  }
  if (texCoordMode.testFlag(QSGSimpleTextureNode::MirrorVertically)) {
    const float top = sourceRect.top();
    sourceRect.setTop(sourceRect.bottom());
    sourceRect.setBottom(top);
  }

  const QRectF tex = texture->convertToNormalizedSourceRect(sourceRect);
  auto *vertices = static_cast<LameTexturedPoint2D *>(geometry->vertexData());

  vertices[0] = {
      float(rect.left()), float(rect.top()),
      float(tex.left()), float(tex.top()),
      0.0f, 0.0f
  };
  vertices[1] = {
      float(rect.right()), float(rect.top()),
      float(tex.right()), float(tex.top()),
      1.0f, 0.0f
  };
  vertices[2] = {
      float(rect.left()), float(rect.bottom()),
      float(tex.left()), float(tex.bottom()),
      0.0f, 1.0f
  };
  vertices[3] = {
      float(rect.right()), float(rect.bottom()),
      float(tex.right()), float(tex.bottom()),
      1.0f, 1.0f
  };
}

LameTextureNode::LameTextureNode()
    : m_geometry(lameTexturedPoint2DAttributes(), 4)
{
  setGeometry(&m_geometry);
  setMaterial(&m_material);
}

LameTextureNode::~LameTextureNode()
{
  if (m_ownsTexture)
    delete m_material.texture();
}

void LameTextureNode::setRect(const QRectF &rect)
{
  if (m_rect == rect)
    return;

  m_rect = rect;
  updateGeometry();
  markDirty(DirtyGeometry | DirtyMaterial);
}

void LameTextureNode::setSourceRect(const QRectF &rect)
{
  if (m_sourceRect == rect)
    return;

  m_sourceRect = rect;
  updateGeometry();
  markDirty(DirtyGeometry);
}

void LameTextureNode::setTextureCoordinatesTransform(QSGSimpleTextureNode::TextureCoordinatesTransformMode mode)
{
  if (m_texCoordMode == mode)
    return;

  m_texCoordMode = mode;
  updateGeometry();
  markDirty(DirtyGeometry);
}

void LameTextureNode::setFiltering(QSGTexture::Filtering filtering)
{
  if (m_material.filtering() == filtering)
    return;

  m_material.setFiltering(filtering);
  markDirty(DirtyMaterial);
}

void LameTextureNode::setLameN(qreal n)
{
  if (m_n == n)
    return;

  m_n = n;
  syncLameToMaterial();
  markDirty(DirtyMaterial);
}

void LameTextureNode::setLameA(qreal a)
{
  if (m_a == a)
    return;

  m_a = a;
  syncLameToMaterial();
  markDirty(DirtyMaterial);
}

void LameTextureNode::setLameB(qreal b)
{
  if (m_b == b)
    return;

  m_b = b;
  syncLameToMaterial();
  markDirty(DirtyMaterial);
}

void LameTextureNode::setLameSmooth(qreal smooth)
{
  if (m_smooth == smooth)
    return;

  m_smooth = smooth;
  syncLameToMaterial();
  markDirty(DirtyMaterial);
}

void LameTextureNode::setOwnsTexture(bool owns)
{
  m_ownsTexture = owns;
}

void LameTextureNode::setTexture(QSGTexture *texture)
{
  Q_ASSERT(texture);
  if (m_ownsTexture)
    delete m_material.texture();

  m_material.setTexture(texture);
  updateGeometry();
  markDirty(DirtyGeometry | DirtyMaterial);
}

void LameTextureNode::updateGeometry()
{
  updateLameTextureGeometry(&m_geometry, texture(), m_rect, m_sourceRect, m_texCoordMode);
}

void LameTextureNode::syncLameToMaterial()
{
  m_material.setLame(QVector4D(m_n, m_a, m_b, m_smooth));
}

LameTextureProviderNode::LameTextureProviderNode()
    : QObject(nullptr)
{
  setOwnsTexture(false);
}

void LameTextureProviderNode::setTextureProvider(QSGTextureProvider *provider)
{
  if (provider == m_provider)
    return;

  if (m_provider) {
    disconnect(m_provider.data(),
               &QSGTextureProvider::textureChanged,
               this,
               &LameTextureProviderNode::handleTextureChange);
  }

  m_provider = provider;
  setOwnsTexture(false);

  if (m_provider) {
    connect(m_provider.data(),
            &QSGTextureProvider::textureChanged,
            this,
            &LameTextureProviderNode::handleTextureChange);
    handleTextureChange();
  }
}

void LameTextureProviderNode::setSourceOffset(const QPointF &pos)
{
  if (m_pos == pos)
    return;

  m_pos = pos;
  updateSourceRect();
}

void LameTextureProviderNode::setSourceSizeScale(qreal vScale, qreal hScale)
{
  if (m_vScale == vScale && m_hScale == hScale)
    return;

  m_vScale = vScale;
  m_hScale = hScale;
  updateSourceRect();
}

void LameTextureProviderNode::handleTextureChange()
{
  if (!m_provider || !m_provider->texture())
    return;

  setTexture(m_provider->texture());
  setFiltering(m_provider->texture()->filtering());
  updateSourceRect();
}

void LameTextureProviderNode::updateSourceRect()
{
  if (!m_provider || !m_provider->texture())
    return;

  const QSize size = m_provider->texture()->textureSize();
  setSourceRect(QRectF(m_pos, QSizeF(size.width() * m_vScale, size.height() * m_hScale)));
}
