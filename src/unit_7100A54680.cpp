// Wwise (Audiokinetic) 2024.1 code with no symbols: the 3D position path's destructor, end and start (inferred the
// SDK's AkPath.cpp; see unit_7100A54B80.h, the names are not the original's).
#include "unit_7100A54B80.h"

#include "unit_71009CF7B0.h"  // AkRandomNext
#include "unit_71009F6DB0.h"  // TUnk_9FA300::m_pPathTarget

TUnk_A54640::~TUnk_A54640() {
    if (m_pPlayedLists) {
        m_pPlayedLists->Release();
    }
}

void TUnk_A54640::fn_7100A546F0() {
    m_eState = 0;
    m_potentialUsers.term();
    if (m_eMode & 2) {
        if (m_pPlayedLists) {
            m_pPlayedLists->Release();
        }
        m_pPlayedLists = 0;
    }
    m_listTerm.term();
}

// fn_7100A547A0 (inferred Start) is not written yet: a near miss only by its end's order (the original loads
// m_uDurationTicks after storing m_lastPosition and materializes the result separately).

void TUnk_A54640::fn_7100A54A30(TUnk_A54A30Vector& io_position) {
    io_position.X += ((AkReal32)AkRandomNext() / 2147483647.0f * 2.0f - 1.0f) *
                     m_pCurrentList->m_fRangeX;
    io_position.Z += ((AkReal32)AkRandomNext() / 2147483647.0f * 2.0f - 1.0f) *
                     m_pCurrentList->m_fRangeZ;
    io_position.Y += ((AkReal32)AkRandomNext() / 2147483647.0f * 2.0f - 1.0f) *
                     m_pCurrentList->m_fRangeY;
}

void TUnk_A54640::fn_7100A54AE0() {
    for (AkNodeArray<TUnk_9FA300*>::Iterator it = m_potentialUsers.BeginIt(); it != m_potentialUsers.EndIt(); ++it) {
        TUnk_A54A30Vector& position = (*it)->m_pPathTarget->m_position;
        position = position + m_startPosition;
    }
    m_lastPosition = m_startPosition;
}
