#include "game/DictList.h"
#include "game/DictListNode.h"
#include "functions.h"
#include "globals.h"
#include "game/GLUface.h"
#include "game/GLUmesh.h"
#include "game/GLUvertex.h"

void __gl_dictListDelete(DictList *dictList, DictListNode *dictListNode)
{
    int number = dictListNode->m_unk_4;
    *reinterpret_cast<int *>(number + 8) = dictListNode->m_unk_8;
    *reinterpret_cast<int *>(dictListNode->m_unk_8 + 4) = number;
    free(dictListNode);
}

void __gl_meshDiscardExterior(GLUmesh *glUmesh)
{
    GLUface *glUface = glUmesh->m_glUface;
    while (&glUmesh->m_glUface != glUface) {
        GLUface *glUface2 = reinterpret_cast<GLUface *>(glUface->m_unk_0);
        if (!glUface->m_unk_15) {
            __gl_meshZapFace(glUface);
        }
        glUface = glUface2;
    }
}

double __gl_edgeSign(GLUvertex *glUvertex, GLUvertex *glUvertex2, GLUvertex *glUvertex3)
{
    double amount = glUvertex2->m_unk_28 - glUvertex->m_unk_28;
    double amount2 = glUvertex3->m_unk_28 - glUvertex2->m_unk_28;
    if ((amount + amount2) > 0.0) {
        return (glUvertex2->m_unk_30 - glUvertex3->m_unk_30) * amount + (glUvertex2->m_unk_30 - glUvertex->m_unk_30) * amount2;
    }
    return 0.0;
}
