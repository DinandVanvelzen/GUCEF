/*
 *  animpluginOGRE: applies the blend shape weights of a rig logic to the morph poses of an entity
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


#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_CRigLogicMorphSink.h"

namespace GUCEF {
namespace ANIMPLUGINOGRE {

CRigLogicMorphSink::CRigLogicMorphSink( void )
    : ANIMATION::CIRigLogicWeightSink()
    , m_applier( GUCEF_NULL )
    , m_weightOfShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigLogicMorphSink::~CRigLogicMorphSink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicMorphSink::Bind( const ANIMATION::CRigLogicDefinition& definition, COgreMorphWeightApplier& applier )
{GUCEF_TRACE;

    const CORE::CString::StringVector& shapes = definition.GetContent().blendShapes;
    m_applier = &applier;
    m_weightOfShape.assign( shapes.size(), -1 );
    UInt32 found = 0;
    for ( size_t s=0; s<shapes.size(); ++s )
    {
        m_weightOfShape[ s ] = applier.FindWeight( shapes[ s ] );
        if ( m_weightOfShape[ s ] >= 0 )
            ++found;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMorphSink::Unbind( void )
{GUCEF_TRACE;

    m_applier = GUCEF_NULL;
    m_weightOfShape.clear();
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMorphSink::OnRigLogicWeights( const ANIMATION::CRigLogicDefinition&, const Float32* blendShapeWeights, UInt32 blendShapeCount, const Float32*, UInt32 )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_applier )
        return;
    const UInt32 count = blendShapeCount < (UInt32) m_weightOfShape.size() ? blendShapeCount : (UInt32) m_weightOfShape.size();
    for ( UInt32 s=0; s<count; ++s )
        if ( m_weightOfShape[ s ] >= 0 )
            m_applier->SetWeight( (UInt32) m_weightOfShape[ s ], blendShapeWeights[ s ] );
}

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */
