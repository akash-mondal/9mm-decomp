#include "glitch/scene/CBatchMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/IReadFile.h"

void glitch::scene::CBatchMesh::init()
{
}

void glitch::scene::CBatchMesh::getIndexRange(unsigned int &value, unsigned int &value2, const glitch::scene::CBatchMesh::SSegment *segment) const
{
    value = segment->m_unk_10;
    value2 = segment->m_unk_14;
}

void glitch::scene::CBatchMesh::saveSegmentExtraData(const void *data, glitch::io::IWriteFile *writeFile, bool enabled) const
{
}

void glitch::scene::CBatchMesh::loadSegmentExtraData(void *data, glitch::io::IReadFile *readFile, bool enabled)
{
}
