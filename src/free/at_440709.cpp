#include "game/GLUface.h"
#include "game/GLUhalfEdge.h"
#include "game/GLUvertex.h"
#include <cstdlib>

static void KillFace(GLUface *fDel, GLUface *newLface)
{
    GLUhalfEdge *eStart = reinterpret_cast<GLUhalfEdge *>(fDel->m_unk_8);
    GLUhalfEdge *e = eStart;
    do {
        e->m_unk_14 = reinterpret_cast<int>(newLface);
        e = e->m_unk_C;
    } while (e != eStart);

    GLUface *fPrev = reinterpret_cast<GLUface *>(fDel->m_unk_4);
    GLUface *fNext = reinterpret_cast<GLUface *>(fDel->m_unk_0);
    fNext->m_unk_4 = reinterpret_cast<int>(fPrev);
    fPrev->m_unk_0 = reinterpret_cast<int>(fNext);
    std::free(fDel);
}

static void KillVertex(GLUvertex *vDel, GLUvertex *newOrg)
{
    GLUhalfEdge *eStart = vDel->m_glUhalfEdge;
    GLUhalfEdge *e = eStart;
    do {
        e->m_glUvertex = newOrg;
        e = e->m_unk_8;
    } while (e != eStart);

    GLUvertex *vPrev = reinterpret_cast<GLUvertex *>(*reinterpret_cast<int *>(&vDel->m_unk_4));
    GLUvertex *vNext = reinterpret_cast<GLUvertex *>(*reinterpret_cast<int *>(&vDel->m_unk_0));
    *reinterpret_cast<GLUvertex **>(&vNext->m_unk_4) = vPrev;
    *reinterpret_cast<GLUvertex **>(&vPrev->m_unk_0) = vNext;
    std::free(vDel);
}

static void Splice(GLUhalfEdge *a, GLUhalfEdge *b)
{
    GLUhalfEdge *aOnext = a->m_unk_8;
    GLUhalfEdge *bOnext = b->m_unk_8;
    aOnext->m_unk_4->m_unk_C = b;
    bOnext->m_unk_4->m_unk_C = a;
    a->m_unk_8 = bOnext;
    b->m_unk_8 = aOnext;
}

static int MakeFace(GLUhalfEdge *eOrig)
{
    GLUface *fNew = static_cast<GLUface *>(std::malloc(sizeof(GLUface)));
    if (fNew == 0) {
        return 0;
    }

    GLUface *fNext = reinterpret_cast<GLUface *>(eOrig->m_unk_14);
    GLUface *fPrev = reinterpret_cast<GLUface *>(fNext->m_unk_4);
    fNew->m_unk_4 = reinterpret_cast<int>(fPrev);
    fPrev->m_unk_0 = reinterpret_cast<int>(fNew);
    fNew->m_unk_0 = reinterpret_cast<int>(fNext);
    fNext->m_unk_4 = reinterpret_cast<int>(fNew);

    fNew->m_unk_8 = reinterpret_cast<int>(eOrig);
    reinterpret_cast<int *>(fNew)[3] = 0;
    reinterpret_cast<int *>(fNew)[4] = 0;
    fNew->m_unk_14 = false;
    fNew->m_unk_15 = fNext->m_unk_15;

    GLUhalfEdge *e = eOrig;
    do {
        e->m_unk_14 = reinterpret_cast<int>(fNew);
        e = e->m_unk_C;
    } while (e != eOrig);

    return 1;
}

static void KillEdge(GLUhalfEdge *eDel)
{
    if (eDel->m_unk_4 < eDel) {
        eDel = eDel->m_unk_4;
    }

    GLUhalfEdge *eNext = reinterpret_cast<GLUhalfEdge *>(eDel->m_unk_0);
    GLUhalfEdge *ePrev = reinterpret_cast<GLUhalfEdge *>(eDel->m_unk_4->m_unk_0);
    reinterpret_cast<GLUhalfEdge *>(eNext->m_unk_4)->m_unk_0 = reinterpret_cast<int>(ePrev);
    reinterpret_cast<GLUhalfEdge *>(ePrev->m_unk_4)->m_unk_0 = reinterpret_cast<int>(eNext);
    std::free(eDel);
}

int __gl_meshDelete(GLUhalfEdge *eDel)
{
    GLUhalfEdge *eDelSym = eDel->m_unk_4;
    int joiningLoops = 0;

    if (eDel->m_unk_14 != eDelSym->m_unk_14) {
        joiningLoops = 1;
        KillFace(reinterpret_cast<GLUface *>(eDel->m_unk_14),
                 reinterpret_cast<GLUface *>(eDelSym->m_unk_14));
    }

    if (eDel->m_unk_8 == eDel) {
        KillVertex(eDel->m_glUvertex, 0);
    } else {
        reinterpret_cast<GLUface *>(eDel->m_unk_4->m_unk_14)->m_unk_8 =
            reinterpret_cast<int>(eDel->m_unk_4->m_unk_C);
        eDel->m_glUvertex->m_glUhalfEdge = eDel->m_unk_8;
        Splice(eDel, eDel->m_unk_4->m_unk_C);
        if (!joiningLoops) {
            if (!MakeFace(eDel)) {
                return 0;
            }
        }
    }

    if (eDelSym->m_unk_8 == eDelSym) {
        KillVertex(eDelSym->m_glUvertex, 0);
        KillFace(reinterpret_cast<GLUface *>(eDelSym->m_unk_14), 0);
    } else {
        reinterpret_cast<GLUface *>(eDel->m_unk_14)->m_unk_8 =
            reinterpret_cast<int>(eDelSym->m_unk_4->m_unk_C);
        eDelSym->m_glUvertex->m_glUhalfEdge = eDelSym->m_unk_8;
        Splice(eDelSym, eDelSym->m_unk_4->m_unk_C);
    }

    KillEdge(eDel);
    return 1;
}
