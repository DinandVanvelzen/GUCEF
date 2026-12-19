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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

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
 *  The behavior tree definitions by name, as the run behavior nodes of a tree find the trees they run.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeRegistry
{
    public:

    CBehaviorTreeRegistry( void );

    ~CBehaviorTreeRegistry();

    /** Registers the definition under its name, a definition of the same name is replaced */
    bool Register( const TBehaviorTreeDefinitionNoLockPtr& definition );

    bool Unregister( const CString& name );

    bool Find( const CString& name, TBehaviorTreeDefinitionNoLockPtr& definition ) const;

    private:

    CBehaviorTreeRegistry( const CBehaviorTreeRegistry& src );              /**< not implemented, no need */
    CBehaviorTreeRegistry& operator=( const CBehaviorTreeRegistry& src );   /**< not implemented, no need */

    typedef GUCEF::map< CString, TBehaviorTreeDefinitionNoLockPtr >     TDefinitionMap;

    TDefinitionMap m_definitions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H ? */
