#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SLibraryAnimationClips.h"

namespace glitch {
namespace collada {

namespace {
struct SAnimationHeader {
    int m_unk_0[5];
    int m_hasLoops;
    int m_unk_18;
    int m_startTime;
    int m_endTime;
};
}

CSceneNodeAnimator::CSceneNodeAnimator(
    const glitch::collada::CColladaDatabase &db,
    glitch::collada::SLibraryAnimationClips &clips)
    : m_colladaDatabase(db),
      m_blendOutWeight(1.0f),
      m_unk_34(false),
      m_libraryAnimationClips(&clips)
{
    const SAnimationHeader *header = reinterpret_cast<const SAnimationHeader *>(
        reinterpret_cast<const int *>(db.m_resFile->m_file.m_unk_0)[8]);

    m_unk_34 = (header->m_hasLoops != 0);

    CTimelineController *timeline = new CTimelineController();
    if (clips.m_unk_0) {
        timeline->m_libraryAnimationClips = m_libraryAnimationClips;
        if (m_libraryAnimationClips && m_libraryAnimationClips->m_unk_0) {
            timeline->setClip(0);
        } else {
            timeline->m_unk_10 = 0;
            timeline->m_unk_14 = 1;
        }
    } else {
        timeline->setRange(header->m_startTime, header->m_endTime, true);
    }

    m_unk_38 = header->m_startTime;
    m_unk_3C = header->m_endTime;
    m_length = m_unk_3C - m_unk_38;

    setTimelineCtrl(timeline);
    timeline->drop();
}

}
}
