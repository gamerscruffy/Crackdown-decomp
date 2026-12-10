// Filler for vtables that are only partly modelled.
#ifndef CUNMODELLEDVIRTUALS_H
#define CUNMODELLEDVIRTUALS_H

// Stands for N virtuals that are not modelled, so the ones after them land in their retail slots.
template <int N> struct cUnmodelledSlot;
template <int N> class cUnmodelledVirtuals : public cUnmodelledVirtuals<N - 1>
{
    virtual void Unmodelled(cUnmodelledSlot<N>*);
};
template <> class cUnmodelledVirtuals<0> {};

#endif // CUNMODELLEDVIRTUALS_H
