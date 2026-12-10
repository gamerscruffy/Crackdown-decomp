// z:\rtw\depts\prog\libraries\shared\ai\agents\cAgent.h (partial)
#ifndef CAGENT_H
#define CAGENT_H

namespace AI
{
    class cCharacterBrain;

    // Base of the brain's behaviour agents (CD2 name). 15 virtual slots; retail calls OnEnter at +0x20 and OnExit at
    // +0x24 (SetActiveAgent 82158BB8). The other slots are unnamed placeholders.
    class cAgent
    {
    public:
        virtual ~cAgent();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void OnEnter(); // slot 8
        virtual void OnExit();  // slot 9
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();

        cCharacterBrain* m_pBrain; // +0x04 (CD2 layout)
    };
}

#endif // CAGENT_H
