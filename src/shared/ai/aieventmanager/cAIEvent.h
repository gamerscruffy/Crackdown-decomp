// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.h
// cAIEvent: an AI event posted to the AI event manager (retail global 82DE23A4). Size 0x40. Layout from the
// constructor 8213FE38 and the destructor 8213FEE8; primary vtable 8207BDA8, cLinkedListItem table 820C49A0.
// The cLinkedListItem base links the event into the manager's queue (retail Post 82140A40 inserts it after the
// list head at manager +0x84 and counts it at +0xA8).
#ifndef CAIEVENT_H
#define CAIEVENT_H

#include "script/cScriptHost.h"
#include "fundamental/cLinkedListItem.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "fundamental/cString.h"

class cAIEventSubscription;

// Event types, named by retail's name table 82BAA808 (cAIEvent::RetName); 141 entries. Enum name PROVISIONAL.
enum eAIEventType
{
    AIE_BASE = 0,
    AIE_GENERIC = 1,
    AIE_REACHED_DESTINATION = 2,
    AIE_DODGE_FINISHED = 3,
    AIE_ENEMY_APPEARED = 4,
    AIE_ENTITY_APPEARED = 5,
    AIE_CORPSE_APPEARED = 6,
    AIE_GRENADE_APPEARED = 7,
    AIE_DAMAGE_TAKEN = 8,
    AIE_DIED = 9,
    AIE_REINCARNATED = 10,
    AIE_SET_ON_FIRE = 11,
    AIE_END_FIRE = 12,
    AIE_TRIGGER = 13,
    AIE_CAMANIM = 14,
    AIE_DEADPLAYER = 15,
    AIE_DEADBOSS = 16,
    AIE_SOUND = 17,
    AIE_FOOTSTEP_SOUND = 18,
    AIE_WEAPON_SOUND = 19,
    AIE_BULLET_SOUND = 20,
    AIE_EXPLOSION_SOUND = 21,
    AIE_GRENADE_SOUND = 22,
    AIE_PROP_SOUND = 23,
    AIE_HORN_SOUND = 24,
    AIE_VOCAL = 25,
    AIE_PAIN_VOCAL = 26,
    AIE_DANGER_VOCAL = 27,
    AIE_GRENADE_VOCAL = 28,
    AIE_TIMER_FINISHED = 29,
    AIE_OUT_OF_AMMO = 30,
    AIE_LOW_AMMO = 31,
    AIE_TRAVERSAL_FINISHED = 32,
    AIE_RELOAD_FINISHED = 33,
    AIE_EQUIP_ITEM_FINISHED = 34,
    AIE_STORE_ITEM_FINISHED = 35,
    AIE_PICKUP_ITEM_FINISHED = 36,
    AIE_PICKUP_FINISHED = 37,
    AIE_DROP_FINISHED = 38,
    AIE_ENTER_VEHICLE_FINISHED = 39,
    AIE_EXIT_VEHICLE_FINISHED = 40,
    AIE_EJECTED_FROM_VEHICLE = 41,
    AIE_HIJACKING_VEHICLE = 42,
    AIE_CLOSE_ATTACK_FINISHED = 43,
    AIE_PRIMARY_FIRE_FINISHED = 44,
    AIE_SECONDARY_FIRE_FINISHED = 45,
    AIE_THROW_FINISHED = 46,
    AIE_EQUIPMENT_LOST = 47,
    AIE_CARRIED_OBJECT_LOST = 48,
    AIE_SHOT_IN_LEG = 49,
    AIE_TARGET_APPEARED = 50,
    AIE_TARGET_DISAPPEARED = 51,
    AIE_TARGET_FACING_ME = 52,
    AIE_TARGET_NOT_FACING_ME = 53,
    AIE_TARGET_DIED = 54,
    AIE_TARGET_DELETED = 55,
    AIE_TARGET_CHANGED_WEAPON = 56,
    AIE_FACING_TARGET = 57,
    AIE_NOT_FACING_TARGET = 58,
    AIE_TARGET_IN_PROXIMITY = 59,
    AIE_TARGET_NOT_IN_PROXIMITY = 60,
    AIE_PRIMARY_FIRE = 61,
    AIE_SECONDARY_FIRE = 62,
    AIE_THROW = 63,
    AIE_OBJECT_TARGET_FOUND = 64,
    AIE_OBJECT_TARGET_LOST = 65,
    AIE_COMBAT_TARGET_FOUND = 66,
    AIE_COMBAT_TARGET_LOST = 67,
    AIE_VEHICLE_TARGET_FOUND = 68,
    AIE_VEHICLE_TARGET_LOST = 69,
    AIE_TARGET_ENTERED_VEHICLE = 70,
    AIE_TARGET_EXITED_VEHICLE = 71,
    AIE_LEAN_OVER_WALL = 72,
    AIE_NOT_LEAN_OVER_WALL = 73,
    AIE_INVENTORY_WEAPON_CAN_BE_USED = 74,
    AIE_AREA_WEAPON_CAN_BE_USED = 75,
    AIE_AREA_VEHICLE_CAN_BE_USED = 76,
    AIE_DANGEROUS_OBJECT_CAN_BE_USED = 77,
    AIE_TEAM_MEMBER_ADDED = 78,
    AIE_TEAM_MEMBER_REMOVED = 79,
    AIE_TEAM_ENEMY_ADDED = 80,
    AIE_TEAM_ENEMY_REMOVED = 81,
    AIE_TEAM_ENEMY_APPEARED = 82,
    AIE_TEAM_ENEMY_DISAPPEARED = 83,
    AIE_TEAM_ENEMY_STATUS_CHANGED = 84,
    AIE_TEAM_ENEMY_DIED = 85,
    AIE_TEAM_LEADER_CHANGED = 86,
    AIE_ANIMATION_FINISHED = 87,
    AIE_TODDAWN = 88,
    AIE_TODDUSK = 89,
    AIE_TIME_OF_DAY = 90,
    AIE_ZONE = 91,
    AIE_ZONE_PLAYER = 92,
    AIE_ZONE_AIPLAYER = 93,
    AIE_ZONE_PROP = 94,
    AIE_ZONE_EQUIPMENT = 95,
    AIE_ZONE_VEHICLE = 96,
    AIE_ZONE_PROJECTILE = 97,
    AIE_OBJECT_LOCKED = 98,
    AIE_VEHICLE_PICKED_UP = 99,
    AIE_VEHICLE_DROPPED = 100,
    AIE_TOUCHED = 101,
    AIE_TOUCHED_GRENADE = 102,
    AIE_COLLISION = 103,
    AIE_OBJECT_APPROACHING = 104,
    AIE_CUSTOM = 105,
    AIE_DRIVETOAGENT_ARRIVED = 106,
    AIE_BRAKEAGENT_FINISHED = 107,
    AIE_PLAYER_AI_BREAKOUT_ATTEMPT = 108,
    AIE_TIME_PERIOD_CHANGED = 109,
    AIE_TARGETED = 110,
    AIE_HINGED_PROP_ROTATED_TO_MIN = 111,
    AIE_HINGED_PROP_ROTATED_TO_MAX = 112,
    AIE_SLIDING_PROP_SLID_TO_MIN = 113,
    AIE_SLIDING_PROP_SLID_TO_MAX = 114,
    AIE_BOSS_DEATH_CEREMONY = 115,
    AIE_BOSS_DEATH_CEREMONY_GANG = 116,
    AIE_VEHICLE_INOPERABLE = 117,
    AIE_PEDESTRIAN_CROSSING_GREEN = 118,
    AIE_PEDESTRIAN_CROSSING_RED = 119,
    AIE_SHOTS_COUNTER = 120,
    AIE_AI_GRENADE_THROW_ALLOWED = 121,
    AIE_INTELLIFLEE_TIMED_OUT = 122,
    AIE_INTELLIFLEE_TRAPPED = 123,
    AIE_INTELLIFLEE_ESCAPED = 124,
    AIE_ONEOFF_ANIMATION_TRIGGER = 125,
    AIE_INTERESTING_OBJECT = 126,
    AIE_INTERESTING_OBJECT_BASIC_REACTION = 127,
    AIE_INTERESTING_OBJECT_DELETED = 128,
    AIE_WANDERFLEE_TIMED_OUT = 129,
    AIE_GANG_ENFORCER_LEVEL_CHANGED = 130,
    AIE_FRIENDLY_FIRE = 131,
    AIE_HEARD_SUSPICIOUS_SOUND = 132,
    AIE_ATTACKED = 133,
    AIE_ENEMY_DETECTED = 134,
    AIE_LIFT_IN_TRANSIT_UP = 135,
    AIE_LIFT_IN_TRANSIT_DOWN = 136,
    AIE_LIFT_STOPPED_DOWN = 137,
    AIE_LIFT_STOPPED_UP = 138,
    AIE_FINALE_MISSION_COMPLETED = 139,
    AIE_SPEECH_FINISHED = 140,
    AIE_NUM_EVENT_TYPES = 141 // PROVISIONAL name
};

class cAIEvent : public cScriptHost, public Fun_Runtime::cLinkedListItem
{
public:
    cAIEvent(int nType, cScriptHost* pSource); // retail 8213FE38
    // Events come from the AI event pool (retail inlines 82140960 on g_AIEventPool with a null check).
    static void* operator new(size_t nSize);
    virtual ~cAIEvent();                       // retail 8213FEE8 (no .pdata; deleting 82516C80 is shared)

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; } // +0x04 retail 8213FF58 (no .pdata)
    virtual const char* RetName() const { return ms_apEventTypeNames[m_nType]; } // +0x10 retail 8213FF70 (no .pdata)
    virtual Fun_Runtime::cString RetDebugString();  // +0x14 retail 821E5610 (not decompiled)
    // +0x18 retail 821E55B0, PROVISIONAL name: true when the subscription's +0x28 equals this event's source.
    virtual bool MatchesSubscription(const cAIEventSubscription* pSubscription);
    virtual bool HasSource() const { return RetSource() != 0; } // +0x1C retail 8213FF90 (no .pdata) PROVISIONAL name
    // +0x20 retail 8213FFA8 (no .pdata), PROVISIONAL name: Post 82140A40 drops the event when the manager's queue
    // already holds more events than this.
    virtual unsigned int RetMaxQueuedEvents() const { return 0xFFFFFFFF; }

    int RetType() const { return m_nType; }                    // retail 8213FF68 (no .pdata; script name "RetType")
    cScriptHost* RetSource() const { return m_pSource; }       // retail 8213FF88 (no .pdata; script name "RetSource")

    // retail 82BAC98C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
    // retail 82BAA808 PROVISIONAL name: one name per event type. Declared only.
    static const char* ms_apEventTypeNames[];

    int m_nType;                                              // +0x28
    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pSource; // +0x2C (its pointer is at +0x38)
    void* m_pUnknown3C;                                       // +0x3C the constructor zeroes it
};

#include "ai/aieventmanager/cAIEventManager.h"

// Per-event-type list of child event types (a std::vector<int> each; PROVISIONAL names). Static initialisers in
// IntVectorRegistrations.cpp push the children; cAIEventManager::AddSubscription (821E65F8) gives a subscription to a
// type a chained copy for every child type.
struct sIntVector { void* proxy; int* first; int* last; int* end; };
extern void IntVector_PushBack(sIntVector* pVec, const int* pValue); // retail 821E8168

extern sIntVector g_IntVectors[]; // retail 82DF59E0 (16-byte elements, indexed by event type)

__forceinline void* cAIEvent::operator new(size_t nSize)
{
    return g_AIEventPool.Allocate(nSize);
}

#endif // CAIEVENT_H
