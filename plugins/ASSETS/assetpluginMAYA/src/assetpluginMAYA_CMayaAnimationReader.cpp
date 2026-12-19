/*
 *  assetpluginMAYA: CMayaAnimationReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#include "assetpluginMAYA_CMayaNode.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

#include <string.h>

#include "assetpluginMAYA_CMayaAnimationReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaAnimationReader::CMayaAnimationReader( const CMayaScene& scene, const CMayaConnectionIndex& connections )
    : m_scene( scene )
    , m_connections( connections )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaAnimationReader::~CMayaAnimationReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaAnimationReader::IsCurveType( const CORE::CString& type )
{GUCEF_TRACE;

    return type.ByteSize() > 10 && 0 == strncmp( type.C_String(), "animCurve", 9 );
}

/*-------------------------------------------------------------------------*/

Int32
CMayaAnimationReader::FindCurveFor( UInt32 node, const char* key ) const
{GUCEF_TRACE;

    const Int32 connection = m_connections.FindInto( node, key );
    if ( connection < 0 )
        return -1;
    const Int32 source = m_connections.Get( (UInt32) connection ).GetSourceNode();
    return source >= 0 && IsCurveType( m_scene.GetNode( (UInt32) source ).GetType() ) ? source : -1;
}

/*-------------------------------------------------------------------------*/

bool
CMayaAnimationReader::ReadCurve( UInt32 curveNode, CMayaAnimCurve& curve ) const
{GUCEF_TRACE;

    const CMayaNode& node = m_scene.GetNode( curveNode );
    const CMayaAttribute* keys = node.FindAttribute( "ktv" );
    if ( !IsCurveType( node.GetType() ) || GUCEF_NULL == keys || keys->GetComponentCount() < 2 || 0 == keys->GetElementCount() )
        return false;
    const CMayaAttribute* inTangents = node.FindAttribute( "kit" );
    const CMayaAttribute* outTangents = node.FindAttribute( "kot" );
    for ( UInt32 k=0; k<keys->GetElementCount(); ++k )
    {
        const Int32 in = GUCEF_NULL != inTangents ? (Int32) inTangents->GetNumber( k, 0, CMayaAnimCurve::TangentAuto ) : CMayaAnimCurve::TangentAuto;
        const Int32 out = GUCEF_NULL != outTangents ? (Int32) outTangents->GetNumber( k, 0, CMayaAnimCurve::TangentAuto ) : CMayaAnimCurve::TangentAuto;
        curve.AddKey( keys->GetNumber( k, 0, 0.0 ), keys->GetNumber( k, 1, 0.0 ), in, out );
    }
    // the infinity types: 0 holds the value, the others continue the curve
    curve.SetInfinity( 0.0 != node.GetNumber( "pre", 0.0 ) || 0.0 != node.GetNumber( "pst", 0.0 ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
