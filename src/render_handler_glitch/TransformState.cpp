#include "game/render_handler_glitch.h"

template<>
glitch::core::CMatrix4<float>::CMatrix4(
    glitch::core::CMatrix4<float>::eConstructor);

render_handler_glitch::TransformState::TransformState()
    : glitch::core::matrix4(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_44(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_88(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_CC(0, 0, 0, 0)
{
}
