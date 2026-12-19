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

#ifndef GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H
#include "gucefANIMATION_CRigUnitsTransform.h"
#define GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H
#endif /* GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSMATH_H
#include "gucefANIMATION_CRigUnitsMath.h"
#define GUCEF_ANIMATION_CRIGUNITSMATH_H
#endif /* GUCEF_ANIMATION_CRIGUNITSMATH_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSCONTROL_H
#include "gucefANIMATION_CRigUnitsControl.h"
#define GUCEF_ANIMATION_CRIGUNITSCONTROL_H
#endif /* GUCEF_ANIMATION_CRIGUNITSCONTROL_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSSIMULATION_H
#include "gucefANIMATION_CRigUnitsSimulation.h"
#define GUCEF_ANIMATION_CRIGUNITSSIMULATION_H
#endif /* GUCEF_ANIMATION_CRIGUNITSSIMULATION_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSQUERY_H
#include "gucefANIMATION_CRigUnitsQuery.h"
#define GUCEF_ANIMATION_CRIGUNITSQUERY_H
#endif /* GUCEF_ANIMATION_CRIGUNITSQUERY_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSLOOP_H
#include "gucefANIMATION_CRigUnitsLoop.h"
#define GUCEF_ANIMATION_CRIGUNITSLOOP_H
#endif /* GUCEF_ANIMATION_CRIGUNITSLOOP_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSARRAY_H
#include "gucefANIMATION_CRigUnitsArray.h"
#define GUCEF_ANIMATION_CRIGUNITSARRAY_H
#endif /* GUCEF_ANIMATION_CRIGUNITSARRAY_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSNAME_H
#include "gucefANIMATION_CRigUnitsName.h"
#define GUCEF_ANIMATION_CRIGUNITSNAME_H
#endif /* GUCEF_ANIMATION_CRIGUNITSNAME_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSSPLINE_H
#include "gucefANIMATION_CRigUnitsSpline.h"
#define GUCEF_ANIMATION_CRIGUNITSSPLINE_H
#endif /* GUCEF_ANIMATION_CRIGUNITSSPLINE_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H
#include "gucefANIMATION_CRigUnitsHierarchy.h"
#define GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H
#endif /* GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSELEMENT_H
#include "gucefANIMATION_CRigUnitsElement.h"
#define GUCEF_ANIMATION_CRIGUNITSELEMENT_H
#endif /* GUCEF_ANIMATION_CRIGUNITSELEMENT_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSIK_H
#include "gucefANIMATION_CRigUnitsIk.h"
#define GUCEF_ANIMATION_CRIGUNITSIK_H
#endif /* GUCEF_ANIMATION_CRIGUNITSIK_H ? */

#include "gucefANIMATION_CRigUnitRegistry.h"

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

/** The factories of the built-in units: one per family, registered under every name of the family */
class CRigUnitRegistry::CBuiltInFactories
{
    public:

    CORE::CTFactory< CIRigUnit, CRigUnitsTransform, MT::CMutex > transformUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsMath, MT::CMutex > mathUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsControl, MT::CMutex > controlUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsSimulation, MT::CMutex > simulationUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsQuery, MT::CMutex > queryUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsIk, MT::CMutex > ikUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsLoop, MT::CMutex > loopUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsArray, MT::CMutex > arrayUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsName, MT::CMutex > nameUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsSpline, MT::CMutex > splineUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsHierarchy, MT::CMutex > hierarchyUnits;
    CORE::CTFactory< CIRigUnit, CRigUnitsElement, MT::CMutex > elementUnits;
};

/*-------------------------------------------------------------------------*/

CRigUnitRegistry::CRigUnitRegistry( void )
    : m_builtIn( GUCEF_NEW CBuiltInFactories() )
    , m_factory( false, true )
{GUCEF_TRACE;

    CORE::CString::StringVector names;

    CRigUnitsTransform::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->transformUnits );

    names.clear();
    CRigUnitsMath::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->mathUnits );

    names.clear();
    CRigUnitsControl::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->controlUnits );

    names.clear();
    CRigUnitsSimulation::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->simulationUnits );

    names.clear();
    CRigUnitsQuery::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->queryUnits );

    names.clear();
    CRigUnitsIk::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->ikUnits );

    names.clear();
    CRigUnitsLoop::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->loopUnits );

    names.clear();
    CRigUnitsArray::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->arrayUnits );

    names.clear();
    CRigUnitsName::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->nameUnits );

    names.clear();
    CRigUnitsSpline::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->splineUnits );

    names.clear();
    CRigUnitsHierarchy::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->hierarchyUnits );

    names.clear();
    CRigUnitsElement::GetUnitNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RegisterUnit( names[ i ], m_builtIn->elementUnits );
}

/*-------------------------------------------------------------------------*/

CRigUnitRegistry::~CRigUnitRegistry()
{GUCEF_TRACE;

    m_factory.UnregisterAllConcreteFactories();
    GUCEF_DELETE m_builtIn;
    m_builtIn = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigUnitRegistry::NormalizeName( const CORE::CString& unitName )
{GUCEF_TRACE;

    static const char* const prefixes[] =
    {
        "DISPATCH_RigVMDispatch_", "DISPATCH_RigDispatch_", "DISPATCH_FRigVMDispatch_", "DISPATCH_FRigDispatch_", "DISPATCH_",
        "FRigUnit_", "FRigVMFunction_", "FRigVMDispatch_", "FRigDispatch_", "RigVMDispatch_", "RigDispatch_", "FRigVM_"
    };
    static const char* const aliases[][ 2 ] =
    {
        { "SequenceExecution", "Sequence" }, { "Branch", "ControlFlowBranch" }, { "RigVMBranchNode", "ControlFlowBranch" },
        { "RigVMIfNode", "If" }, { "RigVMSelectNode", "Select" }
    };

    CORE::CString name = unitName.Trim( true ).Trim( false );
    const Int32 separator = name.HasSubstr( "::" );
    if ( separator >= 0 )
        name = name.SubstrToIndex( static_cast< UInt32 >( separator ) );
    for ( UInt32 p=0; p<sizeof( prefixes ) / sizeof( prefixes[ 0 ] ); ++p )
    {
        const CORE::CString prefix = prefixes[ p ];
        if ( name.StartsWith( prefix ) )
        {
            name = name.SubstrFromRange( prefix.Length(), name.Length() );
            break;
        }
    }
    for ( UInt32 a=0; a<sizeof( aliases ) / sizeof( aliases[ 0 ] ); ++a )
    {
        if ( name.Equals( aliases[ a ][ 0 ], false ) )
            return aliases[ a ][ 1 ];
    }
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitRegistry::RegisterUnit( const CORE::CString& unitName, TFactory& factory )
{GUCEF_TRACE;

    const CORE::CString name = NormalizeName( unitName );
    if ( name.IsNULLOrEmpty() )
        return false;
    m_factory.RegisterConcreteFactory( name, &factory );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitRegistry::UnregisterUnit( const CORE::CString& unitName )
{GUCEF_TRACE;

    const CORE::CString name = NormalizeName( unitName );
    if ( m_factory.IsConstructible( name ) )
        m_factory.UnregisterConcreteFactory( name );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitRegistry::IsRegistered( const CORE::CString& unitName ) const
{GUCEF_TRACE;

    return !Create( unitName ).IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CRigUnitRegistry::ObtainUnitNames( CORE::CString::StringSet& unitNames ) const
{GUCEF_TRACE;

    TAbstractFactory::TKeySet keys;
    m_factory.ObtainKeySet( keys );
    TAbstractFactory::TKeySet::const_iterator i = keys.begin();
    while ( i != keys.end() )
    {
        unitNames.insert( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CRigUnitRegistry::TProductPtr
CRigUnitRegistry::Create( const CORE::CString& unitName ) const
{GUCEF_TRACE;

    const CORE::CString name = NormalizeName( unitName );
    if ( name.IsNULLOrEmpty() )
        return TProductPtr();
    if ( m_factory.IsConstructible( name ) )
        return m_factory.Create( name );

    // the names are not case sensitive
    TAbstractFactory::TKeySet keys;
    m_factory.ObtainKeySet( keys );
    TAbstractFactory::TKeySet::const_iterator i = keys.begin();
    while ( i != keys.end() )
    {
        if ( name.Equals( *i, false ) )
            return m_factory.Create( *i );
        ++i;
    }
    return TProductPtr();
}

/*-------------------------------------------------------------------------*/

CRigUnitRegistry::TAbstractFactory&
CRigUnitRegistry::GetAbstractFactory( void )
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
