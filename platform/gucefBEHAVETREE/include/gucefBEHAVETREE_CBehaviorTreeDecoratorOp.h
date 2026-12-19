/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One operation of the list that combines the decorators of a node. The list is read in prefix notation: test takes the
 *  result of the decorator with the index of the number, not takes the next operation, and and or take the next number
 *  operations. An empty list means that all the decorators have to hold.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeDecoratorOp
{
    public:

    CBehaviorTreeDecoratorOp( void );

    CBehaviorTreeDecoratorOp( const TBehaviorTreeDecoratorLogic operation, const UInt32 number );

    /** The operation */
    TBehaviorTreeDecoratorLogic GetOperation( void ) const;

    void SetOperation( const TBehaviorTreeDecoratorLogic value );

    /** The index of the decorator of a test, the number of operands of and, or and not */
    UInt32 GetNumber( void ) const;

    void SetNumber( const UInt32 value );


    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaviorTreeDecoratorOp& other ) const;

    bool operator!=( const CBehaviorTreeDecoratorOp& other ) const;

    private:

    TBehaviorTreeDecoratorLogic m_operation;
    UInt32 m_number;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H ? */
