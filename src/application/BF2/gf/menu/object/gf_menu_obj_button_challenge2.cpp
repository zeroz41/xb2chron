#include "classes/gf/GfMenuObjButtonChallenge2.h"
#include "classes/gf/GfMenuObjButtonChallenge2/MainListener.h"
#include "classes/gf/GfMenuObjButtonChallenge2/RingListener.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/ui/UICtrlManager.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIShapeRing.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfMenuObjUtil.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "ui/EventData.h"
#include "ui/UIUtil.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

// 2.0.0's symbols name it. initialize keeps LAY_main's display priority; open gives it back to the opened object's
// parent outside battle. External: the code reaches it through the GOT
unsigned int GfMenuObjButtonChallenge2::s_DefRootPrio;

// lbl_71009BEB64 (the name is not the original's): a button type's (1-4; 5, random, is drawn before) image
// and animation index; setup, pushChallengeButton, pushChallengeButtonV2 and RingListener::reciveEvent index it
// with a bound check (an array, not a switch: the original adds 1 to the loaded value, not to the table)
static const int s_btnAnimIndex[6] = {0, 0, 1, 2, 3, 0};

GfMenuObjButtonChallenge2::GfMenuObjButtonChallenge2(unsigned int handle)
    : GfMenuObject(handle), m_param(), m_mashCount(0), pad_88(0), pad_8C(0), m_seqId(0), m_seqIndex(0), m_score(0),
      m_speedFactor(1.0f), m_seq(this), m_ctrls(), pad_348(), pad_358(false), m_resultSent(false), pad_35A(0), m_ctrl0(),
      m_updater0() {
    pad_4A0 = false;
    pad_498 = 0;
    m_doneMask = 0;
    m_frame = 0;
    m_elapsed = 0;
    for (Ring& ring : m_rings) {
        ring.m_updater.m_ctrl = nullptr;
    }
}

GfMenuObjButtonChallenge2::~GfMenuObjButtonChallenge2() {
    if (m_rings[0].m_updater.m_ctrl != nullptr) {
        ui::UICtrlManager::get()->delUpdater(m_rings[0].m_updater);
    }
    m_rings[0].m_updater.m_ctrl = nullptr;
    if (m_rings[1].m_updater.m_ctrl != nullptr) {
        ui::UICtrlManager::get()->delUpdater(m_rings[1].m_updater);
    }
    m_rings[1].m_updater.m_ctrl = nullptr;
    if (m_rings[2].m_updater.m_ctrl != nullptr) {
        ui::UICtrlManager::get()->delUpdater(m_rings[2].m_updater);
    }
    m_rings[2].m_updater.m_ctrl = nullptr;
}

void GfMenuObjButtonChallenge2::initialize() {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    if (main.m_object != nullptr) {
        s_DefRootPrio = ui::UIObjectAcc(m_handle).getDispPriority();
        ui::UIObjectAcc(m_handle).setAlpha(1.0f);
        GfMenuObject::attachExternalCall(0x4B, main.m_handle);
        {
#line 146
            MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(main.m_handle, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        GfMenuObject::initialize();
        int count = main.countChild("LAY_challenge_v2@%02d", 1);
        {
        mm::mtl::FixStr<32> name;
        ui::UIObjectAcc(main.m_handle, "POL_ring_v2@01").getSize(true, m_ringSize, m_ringSize);
        ui::UIObjectAcc(main.m_handle, "POL_challenge_hit_a@01").getSize(true, m_hitSize, m_hitSize);
        for (int i = 0; i != count;) {
            i++;
            name.format("LAY_challenge_v2@%02d", i);
#line 163
            RingListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) RingListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(main.searchChild(name.m_str), listener);
            if (listener != nullptr) {
                listener->release();
            }
            name.format("IMG_challenge_btn_push_eff@%02d", i);
            ui::UIObjectAcc(main.m_handle, name.m_str).setIgnoreSize(true);
        }
        }
        ui::UIObjectAcc guide(main.m_handle, "LAY_guide_contents");
        GfMenuObjUtil::FitOption option;
        option.m_keepScaleY = true;
        GfMenuObjUtil::createFitPlugin(main.searchChild("IMG_guide_bg"), guide.m_handle, 0x18, 0, option);
        guide.getPosCenter(m_guidePos);
    }
}

void GfMenuObjButtonChallenge2::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjButtonChallenge2::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjButtonChallenge2::open(GfMenuCallContext* context, unsigned int id, bool flag0, bool flag1) {
    OpenParam param;
    importOpenParam(param, id);
    param.m_option.m_flag0 = flag0;
    param.m_option.m_flag1 = flag1;
    open(context, param, 0);
}

void GfMenuObjButtonChallenge2::importOpenParam(OpenParam& param, unsigned int id) {
    unsigned char* challenge = GfDataBdat::getFP(BDAT_MNU_BtnChallenge2);
    unsigned char* button = GfDataBdat::getFP(BDAT_MNU_ChallengeParam);
    if (!GfMenuBdat::isValidBdatID(challenge, id)) {
        return;
    }
    param.m_speed = (unsigned char)Bdat::getVal(challenge, "Speed", id);
    param.m_wait = Bdat::getVal(challenge, "Wait", id);
    param.m_type = Bdat::getMember(challenge, "Type") != nullptr ? Bdat::getVal(challenge, "Type", id) : 0;
    param.m_buttons.clear();
    for (int i = 1; i != 4; i++) {
        mm::mtl::FixStr<32> column;
        column.format("Param%d", i);
        unsigned char buttonId = Bdat::getVal(challenge, column.m_str, id);
        if (!GfMenuBdat::isValidBdatID(button, buttonId)) {
            continue;
        }
        column.format("BtnType%d", i);
        unsigned char btnType = Bdat::getVal(challenge, column.m_str, id);
        column.format("Point%d", i);
        unsigned char point = Bdat::getVal(challenge, column.m_str, id);
        column.format("Start%d", i);
        unsigned int start = Bdat::getMember(challenge, column.m_str) != nullptr ? static_cast<unsigned int>(Bdat::getVal(challenge, column.m_str, id)) : 0;
        column.format("Hit%d", i);
        unsigned int hit = Bdat::getMember(challenge, column.m_str) != nullptr ? static_cast<unsigned int>(Bdat::getVal(challenge, column.m_str, id)) : 0;
        column.format("End%d", i);
        unsigned int end = Bdat::getMember(challenge, column.m_str) != nullptr ? static_cast<unsigned int>(Bdat::getVal(challenge, column.m_str, id)) : 0;
        unsigned int sweetFrame =
            Bdat::getMember(button, "PushSweetFrame") != nullptr ? static_cast<unsigned int>(Bdat::getVal(button, "PushSweetFrame", buttonId)) : 0;
        Button entry;
        entry.m_btnType = btnType;
        entry.m_inputType = Bdat::getVal(button, "InputType", buttonId);
        entry.m_point = point;
        entry.m_pushRange = Bdat::getVal(button, "PushRange", buttonId);
        entry.m_pushSweetRange = Bdat::getVal(button, "PushSweetRange", buttonId);
        entry.m_mashingCount = Bdat::getVal(button, "MashingCount", buttonId);
        entry.m_mashingTime = Bdat::getVal(button, "MashingTime", buttonId);
        entry.m_start = start;
        entry.m_hit = hit;
        entry.m_end = end;
        entry.m_pushSweetFrame = sweetFrame;
        param.m_buttons.push_back(entry);
    }
}

void GfMenuObjButtonChallenge2::open(GfMenuCallContext* context, unsigned int id, const OptionParam& option) {
    OpenParam param;
    importOpenParam(param, id);
    param.m_option = option;
    open(context, param, 0);
}

void GfMenuObjButtonChallenge2::openSequence(GfMenuCallContext* context, unsigned int id, bool flag0, bool flag1) {
    unsigned short challenge = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_BtnChallengeSeq), "challenge01", id);
    if (challenge == 0) {
        return;
    }
    OpenParam param;
    importOpenParam(param, challenge);
    param.m_option.m_flag0 = flag0;
    param.m_option.m_flag1 = flag1;
    open(context, param, id);
}

void GfMenuObjButtonChallenge2::resume(GfMenuCallContext* context) {
    if (GfMenuObjUtil::checkCCNext(context, 0x4B)) {
        ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x4B));
        if (acc.m_object != nullptr) {
            ui::EventData event;
            event.m_type = 0x101;
            GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
        }
    }
}

void GfMenuObjButtonChallenge2::close(GfMenuCallContext* context) {
    if (GfMenuObjUtil::checkCCNext(context, 0x4B)) {
        ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x4B));
        if (acc.m_object != nullptr) {
            ui::EventData event;
            event.m_type = 0x22;
            GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
        }
    }
}

void GfMenuObjButtonChallenge2::setSpeedFactor(GfMenuCallContext* context, float factor) {
    if (GfMenuObjUtil::checkCCNext(context, 0x4B)) {
        ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x4B));
        if (acc.m_object != nullptr) {
            ui::EventData event;
            event.m_type = 0x102;
            event.m_param0Float = factor;
            GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
        }
    }
}

bool GfMenuObjButtonChallenge2::seqStart() {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    main.setDisp(true);
    m_score = 0;
    m_index = 0;
    m_mashCount = 0;
    pad_88 = 0;
    m_ctrls.clear();
    m_speedFactor = 1.0f;
    GfMenuObject::enableInput(ui::UIObjectAcc(m_handle, "LAY_main").m_handle);
    pad_358 = false;
    m_resultSent = false;
    m_seq.addJob(&GfMenuObjButtonChallenge2::seqAppearCursor);
    return true;
}

void GfMenuObjButtonChallenge2::setupV2(const OpenParam& param) {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    mm::mtl::FixStr<32> name;
    if (m_param.m_buttons.empty()) {
        GfMenuObject::termCallContext(main.m_handle);
    } else {
        for (unsigned int i = 0; i < m_param.m_buttons.size(); i++) {
            name.format("LAY_challenge_v2@%02d", i + 1);
            GfMenuObject::sendOpenEvent(main.searchChild(name.m_str), i, 0.0f);
        }
        m_index = 0;
        m_mashCount = 0;
        pad_498 = 0;
        m_doneMask = 0;
        m_frame = 0;
        m_elapsed = 0.0f;
    }
}

bool GfMenuObjButtonChallenge2::seqRunningV2(float deltaTime) {
    ui::UIObjectAcc main(m_handle, "LAY_challenge_v2");
    mm::mtl::FixStr<32> name;
    ui::EventData event;
    event.m_type = 0x103;
    m_elapsed += GfMenuManager::getUpdateDT() * m_speedFactor;
    float frames = m_elapsed * 30.0f;
    m_frame = static_cast<int>(frames + (frames > 0.0f ? 0.5f : -0.5f));
    unsigned int done = 0;
    for (unsigned int i = 0; i < m_param.m_buttons.size(); i++) {
        if (m_rings[i].m_ctrl.isBusy()) {
            setRingScaleV2(i, m_rings[i].m_ctrl.m_value[0]);
        } else {
            done++;
            unsigned int bit = 1 << i;
            if (!(m_doneMask & bit)) {
                if (m_param.m_buttons[i].m_inputType != 2) {
                    m_index++;
                }
                name.format("LAY_challenge_v2@%02d", i + 1);
                GfMenuObject::sendEvent(main.searchChild(name.m_str), event, 0.0f);
                m_doneMask |= bit;
            }
        }
    }
    unsigned int index = m_index;
    if (index < m_param.m_buttons.size() && m_param.m_buttons[index].m_inputType == 2) {
        if (m_param.m_buttons[index].m_end < m_frame) {
            ui::EventData next(0x104);
            name.format("LAY_challenge_v2@%02d", index + 1);
            GfMenuObject::sendEvent(main.searchChild(name.m_str), next, 0.0f);
            m_index++;
        }
    }
    if (GfMenuManager::isBattleState(8)) {
        GfMenuReference::setVisionTimeRatio(1.0f - static_cast<float>(pad_498) / static_cast<float>(m_frame));
    }
    if (done < m_param.m_buttons.size()) {
        return false;
    }
    if (pad_498 > m_frame) {
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqWaitMashingV2);
    } else {
        event.m_type = 0x104;
        for (unsigned int i = 0; i < m_param.m_buttons.size(); i++) {
            name.format("LAY_challenge_v2@%02d", i + 1);
            GfMenuObject::sendEvent(main.searchChild(name.m_str), event, 0.0f);
        }
        if (!m_resultSent) {
            unsigned int handle = GfMenuObject::getAttachedObject(0x4B);
            unsigned int score = m_score;
            if (m_seqId != 0) {
                score = m_score / (m_seqIndex + 1);
            }
            GfMenuObject::addResultCallContext(handle, 2, score);
            m_resultSent = true;
        }
    }
    m_seq.addJob(&GfMenuObjButtonChallenge2::seqCheckSequence);
    return true;
}

bool GfMenuObjButtonChallenge2::seqClose(float deltaTime) {
    if (m_ctrls.empty()) {
        ui::UIObjectAcc main(m_handle, "LAY_main");
        if (m_param.m_option.m_speed > 0.0f) {
            if (main.isDisp()) {
                GfMenuObjUtil::CtrlParam param;
                param.m_methods = 2;
                param.m_time = m_param.m_option.m_speed;
                param.m_startFlags = 10;
                m_ctrls.push_back(GfMenuObjUtil::startCtrl(main.m_handle, param, nullptr));
            }
        } else {
            main.setDisp(false);
        }
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    return m_ctrls.empty();
}

bool GfMenuObjButtonChallenge2::seqEnd(float deltaTime) {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    main.setDisp(false);
    GfMenuObject::termCallContext(GfMenuObject::getAttachedObject(0x4B));
    return true;
}

void GfMenuObjButtonChallenge2::pushChallengeButtonV2(unsigned char btnType) {
    if (m_index >= m_param.m_buttons.size()) {
        return;
    }
    if (m_frame < 3) {
        return;
    }
    const Button& button = m_param.m_buttons[m_index];
    int frame = m_frame - 1;
    if (frame < button.m_start) {
        return;
    }
    unsigned int point;
    bool miss = false;
    if (button.m_inputType == 1) {
        if (button.m_btnType == btnType && frame >= button.m_hit - 1 - button.m_pushSweetFrame && frame < button.m_end) {
            point = button.m_point;
            if (frame <= button.m_hit + button.m_pushSweetFrame + 1) {
                pad_35E = 1;
            } else {
                point = button.m_point >> 1;
                pad_35E = 0;
            }
        } else {
            point = 0;
            miss = true;
        }
        if (m_param.m_type == 0) {
            GfMenuObjUtil::playVibration(static_cast<fw::VibrationID>(1), 1.0f);
        }
    } else {
        if (button.m_inputType != 2) {
            return;
        }
        if (button.m_btnType != btnType) {
            return;
        }
        m_mashCount++;
        if (m_mashCount == button.m_mashingCount) {
            point = button.m_point;
            pad_35E = 1;
            pad_88 = 2;
        } else {
            mm::mtl::FixStr<32> name;
            name.format("IMG_challenge_btn_push_v2@%02d", m_index + 1);
            {
                ui::UIObjectAcc push(m_handle, name.m_str);
                unsigned int type = button.m_btnType;
                int anim = type < 6 ? s_btnAnimIndex[type] : 0;
                push.startAnimationFromIndex(anim + 1, false);
            }
            name.format("IMG_challenge_btn_push_eff@%02d", m_index + 1);
            {
                ui::UIObjectAcc eff(m_handle, name.m_str);
                GfMenuObjUtil::CtrlParam param;
                param.m_time = 3.0f * (1.0f / 30.0f);
                param.m_scale = 1.0f;
                param.m_methods = 0x40000;
                param.m_curve = 3;
                GfMenuObjUtil::startCtrl(eff.m_handle, param, nullptr);
            }
            point = 0;
        }
        if (m_param.m_type == 0) {
            GfMenuObjUtil::playVibration(static_cast<fw::VibrationID>(15), 1.0f);
        }
    }
    if (miss) {
        pad_35A = 2;
        GfMenuObjUtil::playSE(0x32);
    } else {
        if (point == 0) {
            return;
        }
        GfMenuObjUtil::playSE(0x31);
        pad_35A = 1;
        m_score += point;
    }
    ui::UIObjectAcc main(m_handle, "LAY_challenge_v2");
    mm::mtl::FixStr<32> name;
    ui::EventData event(0);
    if (pad_35A == 1) {
        name.format("IMG_challenge_hit_eff_v2@%02d", m_index + 1);
        ui::UIObjectAcc eff(m_handle, name.m_str);
        eff.setDisp(true);
        if (pad_35E == 1) {
            eff.startAnimation("excellent", false);
        } else if (pad_35E == 0) {
            eff.startAnimation("good", false);
        }
    }
    if (button.m_inputType == 1) {
        event.m_type = 0x103;
        if (!(m_doneMask & (1 << m_index))) {
            name.format("LAY_challenge_v2@%02d", m_index + 1);
            GfMenuObject::sendEvent(main.searchChild(name.m_str), event, 0.0f);
            m_doneMask |= 1 << m_index;
        }
    } else {
        event.m_type = 0x104;
        name.format("LAY_challenge_v2@%02d", m_index + 1);
        GfMenuObject::sendEvent(main.searchChild(name.m_str), event, 0.0f);
    }
    m_index++;
}

void GfMenuObjButtonChallenge2::setRingScaleV2(unsigned int index, float scale) {
    mm::mtl::FixStr<32> name;
    name.format("POL_ring_v2@%02d", index + 1);
    ui::UIShape* shape;
    {
        ui::UIObjectAcc acc(m_handle, name.m_str);
        shape = acc.getShape();
        if (shape == nullptr || !shape->getRTTI()->isKindOf(&ui::UIShapeRing::m_rtti)) {
            return;
        }
    }
    static_cast<ui::UIShapeRing*>(shape)->setScale(scale);
}

void GfMenuObjButtonChallenge2::nextChallenge() {
    m_index++;
    if (m_index == m_param.m_buttons.size()) {
        if (!m_resultSent) {
            unsigned int handle = GfMenuObject::getAttachedObject(0x4B);
            unsigned int score = m_score;
            if (m_seqId != 0) {
                score = m_score / (m_seqIndex + 1);
            }
            GfMenuObject::addResultCallContext(handle, 2, score);
            m_resultSent = true;
        }
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqCheckSequence);
    } else {
        setup(m_param, m_index, false);
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqAppearCursor);
    }
}

bool GfMenuObjButtonChallenge2::seqCheckSequence(float deltaTime) {
    bool found = false;
    if (m_seqId != 0) {
        unsigned char* bdat = GfDataBdat::getFP(BDAT_MNU_BtnChallengeSeq);
        mm::mtl::FixStr<32> name;
        m_seqIndex++;
        name.format("challenge%02d", m_seqIndex + 1);
        if (Bdat::getMember(bdat, name.m_str) != nullptr) {
            unsigned short id = Bdat::getVal(bdat, name.m_str, m_seqId);
            if (id != 0) {
                importOpenParam(m_param, id);
                if (m_param.m_buttons.size() != 0 && m_param.m_buttons[0].m_hit != 0 && m_param.m_buttons[0].m_end != 0) {
                    if (pad_4A0) {
                        setupV2(m_param);
                        m_seq.addJob(&GfMenuObjButtonChallenge2::seqRunningV2);
                        pad_4A0 = false;
                    } else {
                        m_seq.addJob(&GfMenuObjButtonChallenge2::seqWaitRestartV2);
                    }
                } else {
                    setup(m_param, 0, false);
                    m_seq.addJob(&GfMenuObjButtonChallenge2::seqAppearCursor);
                    m_index = 0;
                }
                found = true;
            }
        }
    }
    if (found) {
        return true;
    }
    m_seqIndex--;
    if (m_param.m_option.m_flag1) {
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqResultStart);
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqResultWait);
    } else {
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqClose);
    }
    m_seq.addJob(&GfMenuObjButtonChallenge2::seqEnd);
    if (!m_resultSent) {
        unsigned int handle = GfMenuObject::getAttachedObject(0x4B);
        unsigned int score = m_score;
        if (m_seqId != 0) {
            score = m_score / (m_seqIndex + 1);
        }
        GfMenuObject::addResultCallContext(handle, 2, score);
        m_resultSent = true;
    }
    return true;
}

bool GfMenuObjButtonChallenge2::seqAppearCursor(float deltaTime) {
    if (m_param.m_option.m_flag0) {
        return false;
    }
    if (m_ctrls.empty()) {
        ui::UIObjectAcc challenge(m_handle, "LAY_challenge_v2@04");
        ui::UIShape* shape;
        {
            ui::UIObjectAcc acc(m_handle, "POL_ring_v2@04");
            shape = acc.getShape();
            if (shape == nullptr || !shape->getRTTI()->isKindOf(&ui::UIShapeRing::m_rtti)) {
                goto ringDone;
            }
        }
        static_cast<ui::UIShapeRing*>(shape)->setScale(1.0f);
    ringDone:
        challenge.setDispChild(true, "LAY_ring_v2@04");
        if (m_index == 0 && m_param.m_wait != 0) {
            GfMenuObjUtil::CtrlParam param;
            param.m_time = m_param.m_wait * (1.0f / 30.0f);
            param.m_methods = 1;
            param.m_curve = 1;
            m_ctrls.push_back(GfMenuObjUtil::startCtrl(challenge.m_handle, param, nullptr));
        } else {
            challenge.setDisp(true);
        }
        if (m_index < m_param.m_buttons.size() && m_param.m_buttons[m_index].m_inputType == 2) {
            ui::UIObjectAcc acc(m_handle, "POL_ring_v2@04");
            acc.setAlpha(0.0f);
        }
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    if (m_ctrls.begin() != m_ctrls.end()) {
        return false;
    }
    const Button& button = m_param.m_buttons[m_index];
    pad_35A = 0;
    switch (button.m_inputType) {
    case 1:
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqMovePush);
        break;
    case 2:
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqMoveMashing);
        break;
    }
    return true;
}

bool GfMenuObjButtonChallenge2::seqSuccess(float deltaTime) {
    if (m_ctrls.empty()) {
        m_param.m_buttons[m_index];
        GfMenuObjUtil::CtrlParam param;
        param.m_time = 0.25f;
        param.m_methods = 2;
        param.m_startFlags = 10;
        m_ctrls.push_back(GfMenuObjUtil::startCtrl(m_handle, param, "LAY_challenge_v2@04"));
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    if (m_ctrls.begin() != m_ctrls.end()) {
        return false;
    }
    nextChallenge();
    return true;
}

bool GfMenuObjButtonChallenge2::seqFailed(float deltaTime) {
    if (m_ctrls.empty()) {
        m_param.m_buttons[m_index];
        GfMenuObjUtil::CtrlParam param;
        param.m_time = 0.25f;
        param.m_methods = 2;
        param.m_startFlags = 10;
        m_ctrls.push_back(GfMenuObjUtil::startCtrl(m_handle, param, "LAY_challenge_v2@04"));
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    if (m_ctrls.begin() != m_ctrls.end()) {
        return false;
    }
    nextChallenge();
    return true;
}

bool GfMenuObjButtonChallenge2::seqWaitMashing() {
    if (pad_88 == 0 && m_index < m_param.m_buttons.size() && m_param.m_buttons[m_index].m_inputType == 2) {
        unsigned int wait = m_param.m_buttons[m_index].m_mashingTime;
        {
            ui::UIObjectAcc ring(m_handle, "LAY_ring_v2@04");
            ring.setDisp(false);
        }
        {
            ui::UIObjectAcc eff(m_handle, "IMG_challenge_btn_push_eff@04");
            eff.setDisp(true);
            eff.startAnimation("loop", false);
        }
        {
            ui::UIObjectAcc arw(m_handle, "IMG_challenge_btn_push_arw@04");
            arw.setDisp(true);
            arw.startAnimation("loop", false);
        }
        pad_88 = 1;
        pad_8C = wait;
    }
    if (pad_35A == 0 && pad_8C != 0) {
        pad_8C--;
        return false;
    }
    {
        ui::UIObjectAcc eff(m_handle, "IMG_challenge_btn_push_eff@04");
        eff.setDisp(false);
        eff.stopAnimation();
    }
    {
        ui::UIObjectAcc arw(m_handle, "IMG_challenge_btn_push_arw@04");
        arw.setDisp(false);
        arw.stopAnimation();
    }
    if (pad_35A == 1) {
        for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end(); ++it) {
            GfMenuObjUtil::stopCtrl(*it);
        }
        m_ctrls.clear();
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqSuccess);
    } else {
        m_seq.addJob(&GfMenuObjButtonChallenge2::seqFailed);
    }
    pad_88 = 0;
    return true;
}

bool GfMenuObjButtonChallenge2::seqWaitRestartV2(float deltaTime) {
    if (!pad_4A0) {
        return false;
    }
    setupV2(m_param);
    m_seq.addJob(&GfMenuObjButtonChallenge2::seqRunningV2);
    pad_4A0 = false;
    return true;
}

bool GfMenuObjButtonChallenge2::seqResultStart(float deltaTime) {
    if (m_ctrls.empty()) {
        {
            ui::UIObjectAcc main(m_handle, "LAY_main");
            GfMenuObject::disableInput(main.m_handle);
        }
        unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_ChallengeResult);
        if (fp != nullptr) {
            int top = Bdat::getIdTop(fp);
            unsigned int score = m_score;
            if (m_seqId != 0) {
                score = m_score / (m_seqIndex + 1);
            }
            int i = 0;
            int rank = 0;
            unsigned int text = 0;
            for (; i < Bdat::getIdCount(fp); i++) {
                if (score >= (unsigned char)Bdat::getVal(fp, "Point", i + top)) {
                    text = Bdat::getVal(fp, "Text", i + top);
                    rank = i + 1;
                }
            }
            if (text != 0) {
                ui::UIObjectAcc result(m_handle, "LAY_result");
                ui::UIObjectAcc resultText(m_handle, "LAY_result_text");
                ui::UIObjectAcc eff(result.m_handle, "IMG_result_eff");
                {
                    ui::UIObjectAcc txt(result.m_handle, "TXT_result");
                    ui::UIObjectAcc shadow(result.m_handle, "TXT_result_shadow");
                    txt.setText(ui::UIStr(GfDataBdat::getFP(BDAT_menu_ms), text));
                    shadow.setText(ui::UIStr(GfDataBdat::getFP(BDAT_menu_ms), text));
                    if (rank == 3) {
                        txt.setTextFacePattern("element01");
                        txt.setAddColor("txt_bch_result_exc_add");
                        GfMenuObjUtil::setColMulandAdd(shadow.m_handle, "txt_bch_result_exc");
                    } else {
                        txt.setTextFacePattern("element03");
                        txt.setAddColor("txt_bch_result_good_add");
                        GfMenuObjUtil::setColMulandAdd(shadow.m_handle, "txt_bch_result_good");
                    }
                }
                result.setDisp(true);
                resultText.setDisp(true);
                GfMenuObjUtil::CtrlParam param;
                param.m_methods = 0x10000000;
                param.m_motionLib = "cmn_fade_motion_zoom_2";
                param.m_motion = "fade_in";
                param.m_setDefault = true;
                param.m_startFlags = 8;
                m_ctrls.push_back(GfMenuObjUtil::startCtrl(resultText.m_handle, param, nullptr));
                GfMenuObject::addResultCallContext(GfMenuObject::getAttachedObject(0x4B), 3, rank);
                eff.startAnimation("start", false);
            }
        }
        if (m_ctrls.empty()) {
            m_resultWait = 30;
            return true;
        }
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    if (m_ctrls.begin() != m_ctrls.end()) {
        return false;
    }
    m_resultWait = 30;
    return true;
}

bool GfMenuObjButtonChallenge2::seqResultWait(float deltaTime) {
    if (m_resultWait != 0) {
        m_resultWait--;
        return false;
    }
    if (m_ctrls.empty()) {
        ui::UIObjectAcc text(m_handle, "LAY_result_text");
        if (text.isDisp()) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_zoom";
            param.m_motion = "fade_out";
            param.m_setDefault = true;
            param.m_startFlags = 10;
            m_ctrls.push_back(GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr));
        }
    }
    for (unsigned int* it = m_ctrls.begin(); it != m_ctrls.end();) {
        if (GfMenuObjUtil::isBusyCtrl(*it)) {
            ++it;
        } else {
            it = m_ctrls.erase(it);
        }
    }
    if (m_ctrls.begin() != m_ctrls.end()) {
        return false;
    }
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(false);
    return true;
}

bool GfMenuObjButtonChallenge2::seqWaitMashingV2(float deltaTime) {
    if (m_index < m_param.m_buttons.size()) {
        m_frame++;
        if (GfMenuManager::isBattleState(8)) {
            GfMenuReference::setVisionTimeRatio(1.0f - static_cast<float>(pad_498) / static_cast<float>(m_frame));
        }
        if (m_frame < pad_498) {
            return false;
        }
        m_index++;
    }
    ui::UIObjectAcc main(m_handle, "LAY_challenge_v2");
    mm::mtl::FixStr<32> name;
    ui::EventData event;
    event.m_type = 0x104;
    for (unsigned int i = 0; i < m_param.m_buttons.size(); i++) {
        name.format("LAY_challenge_v2@%02d", i + 1);
        GfMenuObject::sendEvent(main.searchChild(name.m_str), event, 0.0f);
    }
    if (!m_resultSent) {
        unsigned int handle = GfMenuObject::getAttachedObject(0x4B);
        unsigned int score = m_score;
        if (m_seqId != 0) {
            score = m_score / (m_seqIndex + 1);
        }
        GfMenuObject::addResultCallContext(handle, 2, score);
        m_resultSent = true;
    }
    return true;
}

}  // namespace gf
