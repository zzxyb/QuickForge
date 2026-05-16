#include "radiustexturematerial.h"

#include <rhi/qrhi.h>

inline static bool isPowerOfTwo(int x)
{
  return x == (x & -x);
}

// UBO layout shared by both opaque and transparent shaders (96 bytes, std140):
//   offset  0  mat4  qt_Matrix    (64 bytes)
//   offset 64  vec2  size         ( 8 bytes)  item size in logical pixels
//   offset 72  float qt_Opacity   ( 4 bytes)  used only by the transparent shader
//   offset 76  float _pad         ( 4 bytes)
//   offset 80  vec4  radii        (16 bytes)  topLeft / topRight / bottomRight / bottomLeft
static constexpr int kOffsetSize    = 64;
static constexpr int kOffsetOpacity = 72;
static constexpr int kOffsetRadii   = 80;

RadiusOpaqueTextureMaterialRhiShader::RadiusOpaqueTextureMaterialRhiShader(int viewCount)
{
  setShaderFileName(VertexStage,   QStringLiteral(":/quickforge/shaders/radiustexture.vert.qsb"),        viewCount);
  setShaderFileName(FragmentStage, QStringLiteral(":/quickforge/shaders/radiusopaquetexture.frag.qsb"), viewCount);
}

bool RadiusOpaqueTextureMaterialRhiShader::updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial)
{
  bool changed = false;
  QByteArray *buf = state.uniformData();
  Q_ASSERT(buf->size() >= kOffsetRadii + 16);

  // --- MVP matrix (offset 0, 64 bytes) ---
  if (state.isMatrixDirty()) {
    const QMatrix4x4 m = state.combinedMatrix();
    memcpy(buf->data(), m.constData(), 64);
    changed = true;
  }

  // --- Item size (offset 64, 8 bytes) ---
  const auto *mat    = static_cast<const RadiusOpaqueTextureMaterial *>(newMaterial);
  const auto *oldMat = static_cast<const RadiusOpaqueTextureMaterial *>(oldMaterial);
  if (!oldMat || mat->size() != oldMat->size()) {
    const QVector2D sz = mat->size();
    memcpy(buf->data() + kOffsetSize, &sz, sizeof(QVector2D));
    changed = true;
  }

  // --- Radii (offset 80, 16 bytes) ---
  if (!oldMat || mat->radii() != oldMat->radii()) {
    const QVector4D r = mat->radii();
    memcpy(buf->data() + kOffsetRadii, &r, sizeof(QVector4D));
    changed = true;
  }

  return changed;
}

void RadiusOpaqueTextureMaterialRhiShader::updateSampledImage(RenderState &state, int binding, QSGTexture **texture,
                                                              QSGMaterial *newMaterial, QSGMaterial *oldMaterial)
{
  if (binding != 1)
    return;

#ifdef QT_NO_DEBUG
  Q_UNUSED(oldMaterial);
#endif
  Q_ASSERT(oldMaterial == nullptr || newMaterial->type() == oldMaterial->type());
  RadiusOpaqueTextureMaterial *tx = static_cast<RadiusOpaqueTextureMaterial *>(newMaterial);
  QSGTexture *t = tx->texture();
  if (!t) {
    *texture = nullptr;
    return;
  }

  t->setFiltering(tx->filtering());
  t->setMipmapFiltering(tx->mipmapFiltering());
  t->setAnisotropyLevel(tx->anisotropyLevel());

  t->setHorizontalWrapMode(tx->horizontalWrapMode());
  t->setVerticalWrapMode(tx->verticalWrapMode());
  if (!state.rhi()->isFeatureSupported(QRhi::NPOTTextureRepeat)) {
    QSize size = t->textureSize();
    const bool isNpot = !isPowerOfTwo(size.width()) || !isPowerOfTwo(size.height());
    if (isNpot) {
      t->setHorizontalWrapMode(QSGTexture::ClampToEdge);
      t->setVerticalWrapMode(QSGTexture::ClampToEdge);
      t->setMipmapFiltering(QSGTexture::None);
    }
  }

  t->commitTextureOperations(state.rhi(), state.resourceUpdateBatch());
  *texture = t;
}

RadiusOpaqueTextureMaterial::RadiusOpaqueTextureMaterial()
    : m_texture(nullptr)
      , m_size(0.0f, 0.0f)
      , m_radii(0.0f, 0.0f, 0.0f, 0.0f)
      , m_filtering(QSGTexture::Nearest)
      , m_mipmap_filtering(QSGTexture::None)
      , m_horizontal_wrap(QSGTexture::ClampToEdge)
      , m_vertical_wrap(QSGTexture::ClampToEdge)
      , m_anisotropy_level(QSGTexture::AnisotropyNone)
{
  // Rounded-corner antialiasing always requires alpha blending.
  setFlag(Blending, true);
}

QSGMaterialType *RadiusOpaqueTextureMaterial::type() const
{
  static QSGMaterialType type;
  return &type;
}

QSGMaterialShader *RadiusOpaqueTextureMaterial::createShader(QSGRendererInterface::RenderMode renderMode) const
{
  Q_UNUSED(renderMode);
  return new RadiusOpaqueTextureMaterialRhiShader(viewCount());
}

void RadiusOpaqueTextureMaterial::setTexture(QSGTexture *texture)
{
  m_texture = texture;
  // Keep Blending always enabled (set in constructor) — rounded corners need it.
}

int RadiusOpaqueTextureMaterial::compare(const QSGMaterial *o) const
{
  Q_ASSERT(o && type() == o->type());
  const RadiusOpaqueTextureMaterial *other = static_cast<const RadiusOpaqueTextureMaterial *>(o);
  Q_ASSERT(m_texture);
  Q_ASSERT(other->texture());

  const qint64 diff = m_texture->comparisonKey() - other->texture()->comparisonKey();
  if (diff != 0)
    return diff < 0 ? -1 : 1;

  // Nodes with different radii or sizes cannot be batched together.
  const float *a = reinterpret_cast<const float *>(&m_radii);
  const float *b = reinterpret_cast<const float *>(&other->m_radii);
  for (int i = 0; i < 4; ++i) {
    if (a[i] != b[i])
      return (a[i] < b[i]) ? -1 : 1;
  }

  return int(m_filtering) - int(other->m_filtering);
}

QSGMaterialType *RadiusTextureMaterial::type() const
{
  static QSGMaterialType type;
  return &type;
}

QSGMaterialShader *RadiusTextureMaterial::createShader(QSGRendererInterface::RenderMode renderMode) const
{
  Q_UNUSED(renderMode);
  return new RadiusTextureMaterialRhiShader(viewCount());
}


RadiusTextureMaterialRhiShader::RadiusTextureMaterialRhiShader(int viewCount)
    : RadiusOpaqueTextureMaterialRhiShader(viewCount)
{
  // Override the fragment shader with the opacity-aware variant.
  setShaderFileName(VertexStage,   QStringLiteral(":/quickforge/shaders/radiustexture.vert.qsb"), viewCount);
  setShaderFileName(FragmentStage, QStringLiteral(":/quickforge/shaders/radiustexture.frag.qsb"), viewCount);
}

bool RadiusTextureMaterialRhiShader::updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial)
{
  bool changed = false;
  QByteArray *buf = state.uniformData();
  Q_ASSERT(buf->size() >= kOffsetRadii + 16);

  // --- Opacity (offset 72, 4 bytes) ---
  if (state.isOpacityDirty()) {
    const float opacity = state.opacity();
    memcpy(buf->data() + kOffsetOpacity, &opacity, sizeof(float));
    changed = true;
  }

  // Matrix, size and radii are handled by the base class.
  changed |= RadiusOpaqueTextureMaterialRhiShader::updateUniformData(state, newMaterial, oldMaterial);

  return changed;
}
