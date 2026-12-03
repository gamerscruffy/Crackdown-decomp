// Z:\RTW\Depts\Prog\Libraries\Shared\Live/Utility/XL_U_cSignal.h
// A Live signal (0x24 bytes, vtable 820AC9D8): Emit (vslot 1) calls vslot 1 of every connected slot.
// Header-only (no XL_U_cSignal.cpp exists); retail emits the bodies in XL_cInvite.cpp's range (first user).
#ifndef XL_U_CSIGNAL_H
#define XL_U_CSIGNAL_H

#include "fundamental/Memory.h"
#include <vector>
#include <algorithm>

namespace Live
{

// PROVISIONAL name: the receiving end (vslot 0 destructor, vslot 1 handler).
class cSlot
{
public:
    virtual ~cSlot() {}
    virtual void OnSignal() = 0; // PROVISIONAL name
};

// PROVISIONAL name: a slot that calls a member function of its owner (cFriendList's: vtable 820ACA6C,
// OnSignal retail 82459600). The 2007 Test build asserts "m_Callback != 0". The owner must have a complete or
// declared inheritance model, so the pointer to member is the 8-byte {function, this adjustment} form.
template <class T>
class cMemberSlot : public cSlot
{
public:
    typedef void (T::*tCallback)();

    void Bind(T* pObject, tCallback callback) // PROVISIONAL name
    {
        m_pObject = pObject;
        m_Callback = callback;
    }

    virtual void OnSignal()
    {
        (m_pObject->*m_Callback)();
    }

    T* m_pObject;         // +0x04 PROVISIONAL name
    tCallback m_Callback; // +0x08
};

// PROVISIONAL name: the abstract base of cSignal (vtable 820E6A88: destructor, pure Emit).
class cSignalBase
{
public:
    virtual ~cSignalBase() {}
    virtual void Emit() = 0;
};

class cSignal : public cSignalBase
{
public:
    typedef std::vector<cSlot*, Fun_Runtime::cAllocator<cSlot*, eMem_XboxLive> > tSlots; // PROVISIONAL name

    virtual ~cSignal() {} // retail 82417A80 (deleting)

    // retail 82417550: calls every slot connected when the emit started; slots disconnected meanwhile are
    // recorded in each in-progress emit's list.
    virtual void Emit()
    {
        tSlots slots(m_Slots);
        tSlots disconnected;
        m_Emitting.push_back(&disconnected);
        for (tSlots::iterator it = slots.begin(); it != slots.end(); ++it)
        {
            // ORIGINAL BUG: the test is inverted; once a slot is disconnected during the emit, only the
            // disconnected slots are still called.
            if (disconnected.empty()
                || std::find(disconnected.begin(), disconnected.end(), *it) != disconnected.end())
            {
                (*it)->OnSignal();
            }
        }
        m_Emitting.erase(std::find(m_Emitting.begin(), m_Emitting.end(), &disconnected));
    }

    void Connect(cSlot* pSlot) // PROVISIONAL name: push_back is retail 8245A110
    {
        m_Slots.push_back(pSlot);
    }

    void Disconnect(cSlot* pSlot) // retail 82417440 PROVISIONAL name
    {
        m_Slots.erase(std::find(m_Slots.begin(), m_Slots.end(), pSlot));
        for (std::vector<tSlots*, Fun_Runtime::cAllocator<tSlots*, eMem_XboxLive> >::iterator it = m_Emitting.begin();
             it != m_Emitting.end(); ++it)
        {
            (*it)->push_back(pSlot);
        }
    }

    tSlots m_Slots; // +0x04 PROVISIONAL name
    std::vector<tSlots*, Fun_Runtime::cAllocator<tSlots*, eMem_XboxLive> > m_Emitting; // +0x14 PROVISIONAL name:
                                                                                     // one disconnect list per Emit in progress
};

// PROVISIONAL name: a slot whose handler receives the signal's argument.
template <class tArg>
class cSlot1
{
public:
    virtual ~cSlot1() {}
    virtual void OnSignal(tArg arg) = 0; // PROVISIONAL name
};

// PROVISIONAL name: the abstract base of cSignal1 (its vtable folds into cSignalBase's 820E6A88).
template <class tArg>
class cSignalBase1
{
public:
    virtual ~cSignalBase1() {}
    virtual void Emit(tArg arg) = 0;
};

// PROVISIONAL name: cSignal with one argument passed through to every slot (same 0x24-byte layout).
// cSignal1<const XINVITE_INFO&>: destructor retail 82417840 (deleting 824178B8), Emit 82458970.
template <class tArg>
class cSignal1 : public cSignalBase1<tArg>
{
public:
    typedef std::vector<cSlot1<tArg>*, Fun_Runtime::cAllocator<cSlot1<tArg>*, eMem_XboxLive> > tSlots;
    typedef std::vector<tSlots*, Fun_Runtime::cAllocator<tSlots*, eMem_XboxLive> > tEmitting;

    virtual ~cSignal1() {}

    // Same walk as cSignal::Emit.
    virtual void Emit(tArg arg)
    {
        tSlots slots(m_Slots);
        tSlots disconnected;
        m_Emitting.push_back(&disconnected);
        for (typename tSlots::iterator it = slots.begin(); it != slots.end(); ++it)
        {
            // ORIGINAL BUG: the test is inverted, as in cSignal::Emit.
            if (disconnected.empty()
                || std::find(disconnected.begin(), disconnected.end(), *it) != disconnected.end())
            {
                (*it)->OnSignal(arg);
            }
        }
        m_Emitting.erase(std::find(m_Emitting.begin(), m_Emitting.end(), &disconnected));
    }

    tSlots m_Slots;        // +0x04 PROVISIONAL name
    tEmitting m_Emitting;  // +0x14 PROVISIONAL name
};

} // namespace Live

#endif
