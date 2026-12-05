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

#ifndef GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H
#include "gucefANIMATION_CSerpentSlitherGenerator.h"
#define GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H
#endif /* GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H
#include "gucefANIMATION_CQuadrupedGaitGenerator.h"
#define GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H
#endif /* GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CBREATHINGGENERATOR_H
#include "gucefANIMATION_CBreathingGenerator.h"
#define GUCEF_ANIMATION_CBREATHINGGENERATOR_H
#endif /* GUCEF_ANIMATION_CBREATHINGGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CSWAYGENERATOR_H
#include "gucefANIMATION_CSwayGenerator.h"
#define GUCEF_ANIMATION_CSWAYGENERATOR_H
#endif /* GUCEF_ANIMATION_CSWAYGENERATOR_H ? */

#include "gucefANIMATION_CProceduralClipGeneratorRegistry.h"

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
class CProceduralClipGeneratorRegistry::CBuiltInFactories
{
    public:

    CORE::CTFactory< CIProceduralClipGenerator, CSerpentSlitherGenerator, MT::CMutex > serpentSlitherGenerator;
    CORE::CTFactory< CIProceduralClipGenerator, CQuadrupedGaitGenerator, MT::CMutex > quadrupedGaitGenerator;
    CORE::CTFactory< CIProceduralClipGenerator, CBreathingGenerator, MT::CMutex > breathingGenerator;
    CORE::CTFactory< CIProceduralClipGenerator, CSwayGenerator, MT::CMutex > swayGenerator;
};

/*-------------------------------------------------------------------------*/

CProceduralClipGeneratorRegistry::CProceduralClipGeneratorRegistry( void )
    : m_builtIn( GUCEF_NEW CBuiltInFactories() )
    , m_factory( false, true )
{GUCEF_TRACE;

    RegisterType( CSerpentSlitherGenerator::TypeName, m_builtIn->serpentSlitherGenerator );
    RegisterType( CQuadrupedGaitGenerator::TypeName, m_builtIn->quadrupedGaitGenerator );
    RegisterType( CBreathingGenerator::TypeName, m_builtIn->breathingGenerator );
    RegisterType( CSwayGenerator::TypeName, m_builtIn->swayGenerator );
}

/*-------------------------------------------------------------------------*/

CProceduralClipGeneratorRegistry::~CProceduralClipGeneratorRegistry()
{GUCEF_TRACE;

    m_factory.UnregisterAllConcreteFactories();
    GUCEF_DELETE m_builtIn;
    m_builtIn = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralClipGeneratorRegistry::RegisterType( const CORE::CString& typeName, TFactory& factory )
{GUCEF_TRACE;

    if ( typeName.IsNULLOrEmpty() )
        return false;
    m_factory.RegisterConcreteFactory( typeName, &factory );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProceduralClipGeneratorRegistry::UnregisterType( const CORE::CString& typeName )
{GUCEF_TRACE;

    if ( m_factory.IsConstructible( typeName ) )
        m_factory.UnregisterConcreteFactory( typeName );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralClipGeneratorRegistry::IsRegistered( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    return m_factory.IsConstructible( typeName );
}

/*-------------------------------------------------------------------------*/

void
CProceduralClipGeneratorRegistry::ObtainTypeNames( CORE::CString::StringSet& typeNames ) const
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

CProceduralClipGeneratorRegistry::TProductPtr
CProceduralClipGeneratorRegistry::Create( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    if ( typeName.IsNULLOrEmpty() )
        return TProductPtr();
    return m_factory.Create( typeName );
}

/*-------------------------------------------------------------------------*/

CProceduralClipGeneratorRegistry::TProductPtr
CProceduralClipGeneratorRegistry::CreateConfigured( const CORE::CString& typeName, const CORE::CDataNode& settings, CORE::CString& problem ) const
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

CProceduralClipGeneratorRegistry::TAbstractFactory&
CProceduralClipGeneratorRegistry::GetAbstractFactory( void )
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
