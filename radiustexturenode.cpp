#include "radiustexturenode.h"

static void qsgsimpletexturenode_update(QSGGeometry *g,
                                        QSGTexture *texture,
                                        const QRectF &rect,
                                        QRectF sourceRect,
                                        QSGSimpleTextureNode::TextureCoordinatesTransformMode texCoordMode)
{
  if (!texture)
    return;

  if (!sourceRect.width() || !sourceRect.height()) {
    QSize ts = texture->textureSize();
    sourceRect = QRectF(0, 0, ts.width(), ts.height());
  }

  if (texCoordMode.testFlag(QSGSimpleTextureNode::MirrorHorizontally)) {
    float tmp = sourceRect.left();
    sourceRect.setLeft(sourceRect.right());
    sourceRect.setRight(tmp);
  }
  if (texCoordMode.testFlag(QSGSimpleTextureNode::MirrorVertically)) {
    float tmp = sourceRect.top();
    sourceRect.setTop(sourceRect.bottom());
    sourceRect.setBottom(tmp);
  }

  QSGGeometry::updateTexturedRectGeometry(g, rect, texture->convertToNormalizedSourceRect(sourceRect));
}

RadiusTextureNode::RadiusTextureNode()
    : QSGGeometryNode()
      , m_geometry(QSGGeometry::defaultAttributes_TexturedPoint2D(), 4)
      , m_texCoordMode(QSGSimpleTextureNode::NoTransform)
      , m_isAtlasTexture(false)
      , m_ownsTexture(false)
{
  setGeometry(&m_geometry);
  setMaterial(&m_material);
  setOpaqueMaterial(&m_opaquematerial);
  m_material.setMipmapFiltering(QSGTexture::None);
  m_opaquematerial.setMipmapFiltering(QSGTexture::None);
#ifdef QSG_RUNTIME_DESCRIPTION
  qsgnode_set_description(this, QLatin1String("tradiusimage"));
#endif
}

RadiusTextureNode::~RadiusTextureNode()
{
  if (m_ownsTexture) {
    delete m_material.texture();
  }
}

void RadiusTextureNode::setRect(const QRectF &r)
{
  if (m_rect == r) {
    return;
  }

  m_rect = r;
  qsgsimpletexturenode_update(&m_geometry, texture(), m_rect, m_sourceRect, m_texCoordMode);
  syncSizeToMaterials(r);
  markDirty(DirtyGeometry | DirtyMaterial);
}

QRectF RadiusTextureNode::rect() const
{
  return m_rect;
}

void RadiusTextureNode::setSourceRect(const QRectF &r)
{
  if (m_sourceRect == r) {
    return;
  }

  m_sourceRect = r;
  qsgsimpletexturenode_update(&m_geometry, texture(), m_rect, m_sourceRect, m_texCoordMode);
  markDirty(DirtyGeometry);
}

QRectF RadiusTextureNode::sourceRect() const
{
  return m_sourceRect;
}

void RadiusTextureNode::setFiltering(QSGTexture::Filtering filtering)
{
  if (m_material.filtering() == filtering) {
    return;
  }

  m_material.setFiltering(filtering);
  m_opaquematerial.setFiltering(filtering);
  markDirty(DirtyMaterial);
}

QSGTexture::Filtering RadiusTextureNode::filtering() const
{
  return m_material.filtering();
}

void RadiusTextureNode::setTextureCoordinatesTransform(QSGSimpleTextureNode::TextureCoordinatesTransformMode mode)
{
  if (m_texCoordMode == mode) {
    return;
  }

  m_texCoordMode = mode;
  qsgsimpletexturenode_update(&m_geometry, texture(), m_rect, m_sourceRect, m_texCoordMode);
  markDirty(DirtyGeometry | DirtyMaterial);
}

QSGSimpleTextureNode::TextureCoordinatesTransformMode RadiusTextureNode::textureCoordinatesTransform() const
{
  return m_texCoordMode;
}

void RadiusTextureNode::setRadius(qreal radius)
{
  if (radius == m_radius) {
    return;
  }

  m_radius = radius;
  syncRadiiToMaterials();
  markDirty(DirtyMaterial);
}

void RadiusTextureNode::setTopLeftRadius(qreal radius)
{
  if (radius == m_topLeftRadius) {
    return;
  }

  m_topLeftRadius = radius;
  syncRadiiToMaterials();
  markDirty(DirtyMaterial);
}

void RadiusTextureNode::setTopRightRadius(qreal radius)
{
  if (radius == m_topRightRadius) {
    return;
  }

  m_topRightRadius = radius;
  syncRadiiToMaterials();
  markDirty(DirtyMaterial);
}

void RadiusTextureNode::setBottomLeftRadius(qreal radius)
{
  if (radius == m_bottomLeftRadius) {
    return;
  }

  m_bottomLeftRadius = radius;
  syncRadiiToMaterials();
  markDirty(DirtyMaterial);
}

void RadiusTextureNode::setBottomRightRadius(qreal radius)
{
  if (radius == m_bottomRightRadius) {
    return;
  }

  m_bottomRightRadius = radius;
  syncRadiiToMaterials();
  markDirty(DirtyMaterial);
}

void RadiusTextureNode::setOwnsTexture(bool owns)
{
  m_ownsTexture = owns;
}

bool RadiusTextureNode::ownsTexture() const
{
  return m_ownsTexture;
}

void RadiusTextureNode::setTexture(QSGTexture *texture)
{
  Q_ASSERT(texture);
  if (m_ownsTexture) {
    delete m_material.texture();
  }

  m_material.setTexture(texture);
  m_opaquematerial.setTexture(texture);
  qsgsimpletexturenode_update(&m_geometry, texture, m_rect, m_sourceRect, m_texCoordMode);

  DirtyState dirty = DirtyMaterial;
  bool wasAtlas = m_isAtlasTexture;
  m_isAtlasTexture = texture->isAtlasTexture();
  if (wasAtlas || m_isAtlasTexture)
    dirty |= DirtyGeometry;
  markDirty(dirty);
}

QSGTexture *RadiusTextureNode::texture() const
{
  return m_material.texture();
}

// ---------------------------------------------------------------------------
// Protected helpers
// ---------------------------------------------------------------------------

void RadiusTextureNode::syncSizeToMaterials(const QRectF &r)
{
  const QVector2D sz(static_cast<float>(r.width()), static_cast<float>(r.height()));
  m_material.setSize(sz);
  m_opaquematerial.setSize(sz);
}

void RadiusTextureNode::syncRadiiToMaterials()
{
  // A negative value means "inherit from the global radius".
  auto effective = [this](float perCorner) -> float {
    return (perCorner >= 0.0f) ? perCorner : m_radius;
  };
  const QVector4D r(
      effective(m_topLeftRadius),
      effective(m_topRightRadius),
      effective(m_bottomRightRadius),
      effective(m_bottomLeftRadius));
  m_material.setRadii(r);
  m_opaquematerial.setRadii(r);
}

void RadiusTextureNode::setMaterialTexture(QSGTexture *texture)
{
  m_material.setTexture(texture);
  m_opaquematerial.setTexture(texture);
}

void RadiusTextureNode::updateMaterialAntialiasing()
{
  // Antialiasing is handled entirely in the fragment shader (SDF edge blend).
  // Nothing extra is needed at the material level.
}

bool RadiusTextureNode::updateMaterialBlending()
{
  // Blending is unconditionally enabled in RadiusOpaqueTextureMaterial’s
  // constructor, so there is nothing to toggle here. Return false to indicate
  // that the blending state did not change.
  return false;
}

void RadiusTextureNode::updateGeometry()
{
  qsgsimpletexturenode_update(&m_geometry, texture(), m_rect, m_sourceRect, m_texCoordMode);
  syncSizeToMaterials(m_rect);
  markDirty(DirtyGeometry | DirtyMaterial);
}

void RadiusTextureNode::updateTexturedRadiusGeometry(const QRectF &rect, const QRectF &textureRect)
{
  qsgsimpletexturenode_update(&m_geometry, texture(), rect, textureRect, m_texCoordMode);
  syncSizeToMaterials(rect);
}

RadiusTextureProviderNode::RadiusTextureProviderNode()
    : QObject(nullptr)
{
  setOwnsTexture(false);
}

void RadiusTextureProviderNode::setTextureProvider(QSGTextureProvider *p)
{
  if (p == m_provider) {
    return;
  }

  if (m_provider) {
    disconnect(m_provider.data(),
               &QSGTextureProvider::textureChanged,
               this,
               &RadiusTextureProviderNode::handleTextureChange);
  }

  m_provider = p;
  setOwnsTexture(false);

  if (m_provider) {
    connect(m_provider.data(),
            &QSGTextureProvider::textureChanged,
            this,
            &RadiusTextureProviderNode::handleTextureChange);
    handleTextureChange();
  }
}

void RadiusTextureProviderNode::setSourceOffset(const QPointF &pos)
{
  if (m_pos == pos) {
    return;
  }

  m_pos = pos;
  updateSourceRect();
}

void RadiusTextureProviderNode::setSourceSizeScale(qreal vScale, qreal hScale)
{
  if (m_vScale == vScale && m_hScale == hScale) {
    return;
  }

  m_vScale = vScale;
  m_hScale = hScale;
  updateSourceRect();
}

void RadiusTextureProviderNode::handleTextureChange()
{
  if (!m_provider || !m_provider->texture()) {
    return;
  }

  setTexture(m_provider->texture());
  setFiltering(m_provider->texture()->filtering());
  updateSourceRect();
}

void RadiusTextureProviderNode::updateSourceRect()
{
  if (!m_provider || !m_provider->texture()) {
    return;
  }

  const QSize size = m_provider->texture()->textureSize();
  setSourceRect(QRectF(m_pos, QSizeF(size.width() * m_vScale, size.height() * m_hScale)));
}
