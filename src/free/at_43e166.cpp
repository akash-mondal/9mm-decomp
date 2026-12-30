#include "game/GLUface.h"
#include "game/GLUhalfEdge.h"
#include "game/GLUvertex.h"

extern double __gl_edgeSign(GLUvertex *u, GLUvertex *v, GLUvertex *w);
extern GLUhalfEdge *__gl_meshConnect(GLUhalfEdge *eOrg, GLUhalfEdge *eDst);

static bool VertLeq(GLUvertex *u, GLUvertex *v)
{
    return (u->m_unk_28 < v->m_unk_28) ||
           (u->m_unk_28 == v->m_unk_28 && u->m_unk_30 <= v->m_unk_30);
}

static bool EdgeGoesLeft(GLUhalfEdge *e)
{
    return VertLeq(e->m_unk_4->m_glUvertex, e->m_glUvertex);
}

static bool EdgeGoesRight(GLUhalfEdge *e)
{
    return VertLeq(e->m_glUvertex, e->m_unk_4->m_glUvertex);
}

static GLUhalfEdge *Lprev(GLUhalfEdge *e)
{
    return e->m_unk_8->m_unk_4;
}

static GLUhalfEdge *Rprev(GLUhalfEdge *e)
{
    return e->m_unk_4->m_unk_8;
}

int __gl_meshTessellateMonoRegion(GLUface *face)
{
    GLUhalfEdge *up = reinterpret_cast<GLUhalfEdge *>(face->m_unk_8);
    while (VertLeq(up->m_unk_4->m_glUvertex, up->m_glUvertex)) {
        up = Lprev(up);
    }
    while (VertLeq(up->m_glUvertex, up->m_unk_4->m_glUvertex)) {
        up = up->m_unk_C;
    }
    GLUhalfEdge *lo = Lprev(up);

    while (up->m_unk_C != lo) {
        if (VertLeq(up->m_unk_4->m_glUvertex, lo->m_glUvertex)) {
            while (lo->m_unk_C != up &&
                   (EdgeGoesLeft(lo->m_unk_C) ||
                    __gl_edgeSign(lo->m_glUvertex, lo->m_unk_4->m_glUvertex,
                                  lo->m_unk_C->m_unk_4->m_glUvertex) <= 0.0)) {
                GLUhalfEdge *tempHalfEdge = __gl_meshConnect(lo->m_unk_C, lo);
                if (tempHalfEdge == 0) {
                    return 0;
                }
                lo = tempHalfEdge->m_unk_4;
            }
            lo = Lprev(lo);
        } else {
            while (lo->m_unk_C != up &&
                   (EdgeGoesRight(up->m_unk_8->m_unk_4) ||
                    __gl_edgeSign(up->m_unk_4->m_glUvertex, up->m_glUvertex,
                                  up->m_unk_8->m_unk_4->m_glUvertex) >= 0.0)) {
                GLUhalfEdge *tempHalfEdge = __gl_meshConnect(up, up->m_unk_8->m_unk_4);
                if (tempHalfEdge == 0) {
                    return 0;
                }
                up = tempHalfEdge->m_unk_4;
            }
            up = up->m_unk_C;
        }
    }

    while (lo->m_unk_C->m_unk_C != up) {
        GLUhalfEdge *tempHalfEdge = __gl_meshConnect(lo->m_unk_C, lo);
        if (tempHalfEdge == 0) {
            return 0;
        }
        lo = tempHalfEdge->m_unk_4;
    }

    return 1;
}
