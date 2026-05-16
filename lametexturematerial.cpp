#include "lametexturematerial.h"

#include <rhi/qrhi.h>

static constexpr int kOffsetLame = 64;
static constexpr int kOffsetOpacity = 80;

LameTextureMaterialRhiShader::LameTextureMaterialRhiShader(int viewCount)
{
  setShaderFileName(VertexStage, QStringLiteral(":/quickforge/shaders/lametexture.vert.qsb"), viewCount);
  setShaderFileName(FragmentStage, QStringLiteral(":/quickforge/shaders/lametexture.frag.qsb"), viewCount);
}

bool LameTextureMaterialRhiShader::updateUniformData(RenderState &state, QSGMaterial *newMaterial, QSGMaterial *oldMaterial)
{
  bool changed = false;
  QByteArray *buf = state.uniformData();
  Q_ASSERT(buf->size() >= kOffsetOpacity + int(sizeof(float)));

  if (state.isMatrixDirty()) {
    const QMatrix4x4 matrix = state.combinedMatrix();
    memcpy(buf->data(), matrix.constData(), 64);
    changed = true;
  }

  const auto *mat = static_cast<const LameTextureMaterial *>(newMaterial);
  const auto *oldMat = static_cast<const LameTextureMaterial *>(oldMaterial);
  if (!oldMat || mat->lame() != oldMat->lame()) {
    const QVector4D lame = mat->lame();
    memcpy(buf->data() + kOffsetLame, &lame, sizeof(QVector4D));
    changed = true;
  }
  if (!oldMat || state.isOpacityDirty()) {
    const float opacity = state.opacity();
    memcpy(buf->data() + kOffsetOpacity, &opacity, sizeof(float));
    changed = true;
  }

  return changed;
}

void LameTextureMaterialRhiShader::updateSampledImage(RenderState &state, int binding, QSGTexture **texture,
                                                      QSGMaterial *newMaterial, QSGMaterial *oldMaterial)
{
  Q_UNUSED(oldMaterial);
  if (binding != 1)
    return;

  auto *mat = static_cast<LameTextureMaterial *>(newMaterial);
  QSGTexture *t = mat->texture();
  if (!t) {
    *texture = nullptr;
    return;
  }

  t->setFiltering(mat->filtering());
  t->setMipmapFiltering(mat->mipmapFiltering());
  t->setHorizontalWrapMode(QSGTexture::ClampToEdge);
  t->setVerticalWrapMode(QSGTexture::ClampToEdge);
  t->commitTextureOperations(state.rhi(), state.resourceUpdateBatch());
  *texture = t;
}

LameTextureMaterial::LameTextureMaterial()
    : m_lame(4.0f, 0.5f, 0.5f, 1.0f)
      , m_filtering(QSGTexture::Nearest)
      , m_mipmap_filtering(QSGTexture::None)
{
  setFlag(Blending, true);
}

QSGMaterialType *LameTextureMaterial::type() const
{
  static QSGMaterialType type;
  return &type;
}

QSGMaterialShader *LameTextureMaterial::createShader(QSGRendererInterface::RenderMode renderMode) const
{
  Q_UNUSED(renderMode);
  return new LameTextureMaterialRhiShader(viewCount());
}

int LameTextureMaterial::compare(const QSGMaterial *o) const
{
  Q_ASSERT(o && type() == o->type());
  const auto *other = static_cast<const LameTextureMaterial *>(o);
  if (m_texture && other->m_texture) {
    const qint64 diff = m_texture->comparisonKey() - other->m_texture->comparisonKey();
    if (diff != 0)
      return diff < 0 ? -1 : 1;
  }
  if (m_lame != other->m_lame)
    return m_lame.x() < other->m_lame.x() ? -1 : 1;
  return int(m_filtering) - int(other->m_filtering);
}

void LameTextureMaterial::setTexture(QSGTexture *texture)
{
  m_texture = texture;
}
