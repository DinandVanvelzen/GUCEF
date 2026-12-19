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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H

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
 *  A service of a node of a behavior tree: an external handler that is ticked at an interval while the node runs.
 *  The handler is found by the class name in the CBehaveTaskRegistry.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeServiceDefinition
{
    public:

    CBehaviorTreeServiceDefinition( void );

    /** The class name that the handler is registered for */
    const CString& GetClassName( void ) const;

    void SetClassName( const CString& value );

    /** The name of the service in the tree */
    const CString& GetName( void ) const;

    void SetName( const CString& value );

    /** The seconds between two ticks */
    Float32 GetInterval( void ) const;

    void SetInterval( const Float32 value );

    /** The most that the seconds between two ticks differ from the interval, in both directions */
    Float32 GetRandomDeviation( void ) const;

    void SetRandomDeviation( const Float32 value );

    /** The values that the handler gets */
    const CORE::CDataNode& GetParameters( void ) const;

    void SetParameters( const CORE::CDataNode& value );


    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaviorTreeServiceDefinition& other ) const;

    bool operator!=( const CBehaviorTreeServiceDefinition& other ) const;

    private:

    CString m_className;
    CString m_name;
    Float32 m_interval;
    Float32 m_randomDeviation;
    CORE::CDataNode m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H ? */
