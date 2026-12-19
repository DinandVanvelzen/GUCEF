/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H
#include "gucefANIMATION_CTwoBoneIkModifier.h"
#define GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H
#endif /* GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CLOOKATMODIFIER_H
#include "gucefANIMATION_CLookAtModifier.h"
#define GUCEF_ANIMATION_CLOOKATMODIFIER_H
#endif /* GUCEF_ANIMATION_CLOOKATMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CBREATHINGMODIFIER_H
#include "gucefANIMATION_CBreathingModifier.h"
#define GUCEF_ANIMATION_CBREATHINGMODIFIER_H
#endif /* GUCEF_ANIMATION_CBREATHINGMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H
#include "gucefANIMATION_CSpringChainModifier.h"
#define GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H
#endif /* GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H
#include "gucefANIMATION_CFullBodyIkModifier.h"
#define GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#include "gucefANIMATION_CRigLogicPoseModifier.h"
#define GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H ? */

#include "gucefANIMATION_CPoseModifierRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The factories of the built-in types */
class CPoseModifierRegistry::CBuiltInFactories
{
    public:

    CORE::CTFactory< CIPoseModifier, CTwoBoneIkModifier, MT::CMutex > twoBoneIkModifier;
    CORE::CTFactory< CIPoseModifier, CLookAtModifier, MT::CMutex > lookAtModifier;
    CORE::CTFactory< CIPoseModifier, CBreathingModifier, MT::CMutex > breathingModifier;
    CORE::CTFactory< CIPoseModifier, CSpringChainModifier, MT::CMutex > springChainModifier;
    CORE::CTFactory< CIPoseModifier, CFullBodyIkModifier, MT::CMutex > fullBodyIkModifier;
    CORE::CTFactory< CIPoseModifier, CRigLogicPoseModifier, MT::CMutex > rigLogicModifier;
};

/*-------------------------------------------------------------------------*/

CPoseModifierRegistry::CPoseModifierRegistry( void )
    : m_builtIn( GUCEF_NEW CBuiltInFactories() )
    , m_factory( false, true )
{GUCEF_TRACE;

    RegisterType( CTwoBoneIkModifier::TypeName, m_builtIn->twoBoneIkModifier );
    RegisterType( CLookAtModifier::TypeName, m_builtIn->lookAtModifier );
    RegisterType( CBreathingModifier::TypeName, m_builtIn->breathingModifier );
    RegisterType( CSpringChainModifier::TypeName, m_builtIn->springChainModifier );
    RegisterType( CFullBodyIkModifier::TypeName, m_builtIn->fullBodyIkModifier );
    RegisterType( CRigLogicPoseModifier::TypeName, m_builtIn->rigLogicModifier );
}

/*-------------------------------------------------------------------------*/

CPoseModifierRegistry::~CPoseModifierRegistry()
{GUCEF_TRACE;

    m_factory.UnregisterAllConcreteFactories();
    GUCEF_DELETE m_builtIn;
    m_builtIn = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPoseModifierRegistry::RegisterType( const CORE::CString& typeName, TFactory& factory )
{GUCEF_TRACE;

    if ( typeName.IsNULLOrEmpty() )
        return false;
    m_factory.RegisterConcreteFactory( typeName, &factory );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPoseModifierRegistry::UnregisterType( const CORE::CString& typeName )
{GUCEF_TRACE;

    if ( m_factory.IsConstructible( typeName ) )
        m_factory.UnregisterConcreteFactory( typeName );
}

/*-------------------------------------------------------------------------*/

bool
CPoseModifierRegistry::IsRegistered( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    return m_factory.IsConstructible( typeName );
}

/*-------------------------------------------------------------------------*/

void
CPoseModifierRegistry::ObtainTypeNames( CORE::CString::StringSet& typeNames ) const
{GUCEF_TRACE;

    TAbstractFactory::TKeySet keys;
    m_factory.ObtainKeySet( keys );
    TAbstractFactory::TKeySet::const_iterator i = keys.begin();
    while ( i != keys.end() )
    {
        typeNames.insert( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CPoseModifierRegistry::TProductPtr
CPoseModifierRegistry::Create( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    if ( typeName.IsNULLOrEmpty() )
        return TProductPtr();
    return m_factory.Create( typeName );
}

/*-------------------------------------------------------------------------*/

CPoseModifierRegistry::TProductPtr
CPoseModifierRegistry::CreateConfigured( const CORE::CString& typeName, const CORE::CDataNode& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    TProductPtr product = Create( typeName );
    if ( product.IsNULL() )
    {
        problem = "unknown type \"" + typeName + "\"";
        return TProductPtr();
    }
    if ( !product->LoadConfig( settings ) )
    {
        problem = "the settings of the type \"" + typeName + "\" are not valid";
        return TProductPtr();
    }
    return product;
}

/*-------------------------------------------------------------------------*/

CPoseModifierRegistry::TAbstractFactory&
CPoseModifierRegistry::GetAbstractFactory( void )
{GUCEF_TRACE;

    return m_factory;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
