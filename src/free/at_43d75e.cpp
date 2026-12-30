#include "game/DictList.h"
#include "game/DictListNode.h"
#include "functions.h"
#include "globals.h"
#include "game/GLUface.h"
#include "game/GLUmesh.h"
#include "game/GLUvertex.h"
#include "game/GLUhalfEdge.h"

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

void __gl_dictListDeleteDict(DictList *dictList)
{
    DictList *ptr;
    for (ptr = reinterpret_cast<DictList *>(dictList->m_unk_4); dictList != ptr; ptr = reinterpret_cast<DictList *>(ptr->m_unk_4)) free(ptr);
    free(dictList);
}

int __gl_meshTessellateInterior(GLUmesh *glUmesh)
{
    GLUface *glUface = glUmesh->m_glUface, *v1;
    while (&glUmesh->m_glUface != glUface) {
        v1 = reinterpret_cast<GLUface *>(glUface->m_unk_0);
        if (glUface->m_unk_15) {
            if (!__gl_meshTessellateMonoRegion(glUface)) return 0;
        }
        glUface = v1;
    }
    return 1;
}

int __gl_meshSetWindingNumber(GLUmesh *glUmesh, int value, char a_character)
{
    GLUhalfEdge *glUhalfEdge = glUmesh->m_unk_54;
    while (&glUmesh->m_unk_54 != glUhalfEdge) {
        GLUhalfEdge *glUhalfEdge2 = reinterpret_cast<GLUhalfEdge *>(glUhalfEdge->m_unk_0);
        char a_character2 = *reinterpret_cast<char *>(glUhalfEdge->m_unk_14 + 0x15);
        if (*reinterpret_cast<char *>(glUhalfEdge->m_unk_4->m_unk_14 + 0x15) != a_character2) {
            int number = value;
            if (!a_character2) number = -value;
            glUhalfEdge->m_unk_1C = number;
        } else if (!a_character) glUhalfEdge->m_unk_1C = 0; else {
            if (!__gl_meshDelete(glUhalfEdge)) return 0;
        }
        glUhalfEdge = glUhalfEdge2;
    }
    return 1;
}
