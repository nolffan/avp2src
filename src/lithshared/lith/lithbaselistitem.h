// The element CLithBaseList links, alone: controlfile.cpp has a list of its own.

#ifndef __LITHBASELISTITEM_H__
#define __LITHBASELISTITEM_H__
template<class Type>
class CLithBaseListItem 
{
public:
    Type*   Next()      { return (Type*)m_pNext; };                         // Returns the next element in the list after this one
    Type*   Prev()      { return (Type*)m_pPrev; };                         // Returns the previous element in the list before this one

public:
    friend class CLithBaseList<Type>;

protected:
    Type*   m_pNext;
    Type*   m_pPrev;    
};
#endif
