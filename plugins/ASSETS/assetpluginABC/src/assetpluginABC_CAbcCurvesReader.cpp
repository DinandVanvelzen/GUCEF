/*
 *  assetpluginABC: CAbcCurvesReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#include "assetpluginABC_CAbcCurvesReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcCurvesReader::CAbcCurvesReader( void )
    : m_pointCounts()
    , m_positions()
    , m_type( 0 )
    , m_basis( 0 )
    , m_isPeriodic( false )
    , m_sampleCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcCurvesReader::~CAbcCurvesReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcCurvesReader::Read( const CAbcArchive& archive, UInt32 object, CORE::CString& error )
{GUCEF_TRACE;

    m_pointCounts.clear();
    m_positions.clear();
    m_sampleCount = 0;
    CAbcCompound properties;
    CAbcCompound geom;
    if ( !archive.OpenProperties( object, properties, error ) || !properties.OpenChild( ".geom", geom, error ) )
        return false;
    const Int32 positions = geom.Find( "P" );
    const Int32 counts = geom.Find( "nVertices" );
    const Int32 basis = geom.Find( "curveBasisAndType" );
    GUCEF::vector< Float64 > numbers;
    if ( positions < 0 || counts < 0 || basis < 0 )
    {
        error = "The curves lack their positions, vertex counts or basis and type";
        return false;
    }
    if ( !geom.ReadNumbers( (UInt32) positions, 0, numbers ) )
    {
        error = "The positions of the curves cannot be read";
        return false;
    }
    m_sampleCount = geom.GetHeader( (UInt32) positions ).GetSampleCount();
    for ( size_t n=0; n<numbers.size(); ++n )
        m_positions.push_back( (Float32) numbers[ n ] );
    if ( !geom.ReadNumbers( (UInt32) counts, 0, numbers ) )
    {
        error = "The vertex counts of the curves cannot be read";
        return false;
    }
    for ( size_t n=0; n<numbers.size(); ++n )
        m_pointCounts.push_back( numbers[ n ] < 0.0 ? 0 : (UInt32) numbers[ n ] );
    if ( !geom.ReadNumbers( (UInt32) basis, 0, numbers ) || numbers.size() < 3 )
    {
        error = "The basis and type of the curves cannot be read";
        return false;
    }
    // the bytes are the type, the wrap and the basis
    m_type = (UInt32) numbers[ 0 ];
    m_isPeriodic = 0.0 != numbers[ 1 ];
    m_basis = (UInt32) numbers[ 2 ];
    return true;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt32 >& CAbcCurvesReader::GetPointCounts( void ) const {GUCEF_TRACE; return m_pointCounts; }
const GUCEF::vector< Float32 >& CAbcCurvesReader::GetPositions( void ) const {GUCEF_TRACE; return m_positions; }
bool CAbcCurvesReader::IsPeriodic( void ) const {GUCEF_TRACE; return m_isPeriodic; }
UInt64 CAbcCurvesReader::GetSampleCount( void ) const {GUCEF_TRACE; return m_sampleCount; }

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcCurvesReader::GetTypeName( void ) const
{GUCEF_TRACE;

    return 0 == m_type ? "cubic" : ( 1 == m_type ? "linear" : "variable order" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcCurvesReader::GetBasisName( void ) const
{GUCEF_TRACE;

    switch ( m_basis )
    {
        case 1  : return "bezier";
        case 2  : return "b-spline";
        case 3  : return "catmull-rom";
        case 4  : return "hermite";
        case 5  : return "power";
        default : return "none";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
