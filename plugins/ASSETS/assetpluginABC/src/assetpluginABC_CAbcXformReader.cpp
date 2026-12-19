/*
 *  assetpluginABC: CAbcXformReader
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#ifndef GUCEF_MATH_CTRADIAN_H
#include "gucefMATH_CTRadian.h"
#define GUCEF_MATH_CTRADIAN_H
#endif /* GUCEF_MATH_CTRADIAN_H ? */

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "assetpluginABC_CAbcXformReader.h"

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

namespace {

enum EOperation
{
    OPERATION_SCALE = 0,
    OPERATION_TRANSLATE,
    OPERATION_ROTATE,
    OPERATION_MATRIX,
    OPERATION_ROTATEX,
    OPERATION_ROTATEY,
    OPERATION_ROTATEZ
};

UInt32
GetChannelCount( UInt32 operation )
{
    switch ( operation )
    {
        case OPERATION_SCALE     : return 3;
        case OPERATION_TRANSLATE : return 3;
        case OPERATION_ROTATE    : return 4;
        case OPERATION_MATRIX    : return 16;
        case OPERATION_ROTATEX   : case OPERATION_ROTATEY : case OPERATION_ROTATEZ : return 1;
        default                  : return 0;
    }
}

}

/*-------------------------------------------------------------------------*/

CAbcXformReader::CAbcXformReader( void )
    : m_properties()
    , m_xform()
    , m_valuesIndex( -1 )
    , m_operations()
    , m_inheritsTransform( true )
    , m_unknownOperations( 0 )
    , m_hasStack( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcXformReader::~CAbcXformReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcXformReader::Open( const CAbcArchive& archive, UInt32 object, CORE::CString& error )
{GUCEF_TRACE;

    m_valuesIndex = -1;
    m_operations.clear();
    m_inheritsTransform = true;
    m_unknownOperations = 0;
    m_hasStack = false;

    if ( !archive.OpenProperties( object, m_properties, error ) || !m_properties.OpenChild( ".xform", m_xform, error ) )
        return false;

    GUCEF::vector< Float64 > numbers;
    const Int32 inherits = m_xform.Find( ".inherits" );
    if ( inherits >= 0 && m_xform.ReadNumbers( (UInt32) inherits, 0, numbers ) && !numbers.empty() )
        m_inheritsTransform = 0.0 != numbers[ 0 ];

    const Int32 ops = m_xform.Find( ".ops" );
    m_valuesIndex = m_xform.Find( ".vals" );
    if ( ops < 0 || m_valuesIndex < 0 || !m_xform.ReadNumbers( (UInt32) ops, 0, numbers ) )
        return true;
    for ( size_t o=0; o<numbers.size(); ++o )
    {
        const UInt8 encoded = (UInt8) numbers[ o ];
        if ( 0 == GetChannelCount( encoded >> 4 ) )
            ++m_unknownOperations;
        m_operations.push_back( encoded );
    }
    m_hasStack = 0 == m_unknownOperations && !m_operations.empty();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CAbcXformReader::GetSampleCount( void ) const
{GUCEF_TRACE;

    if ( !m_hasStack || m_valuesIndex < 0 )
        return 1;
    return m_xform.GetHeader( (UInt32) m_valuesIndex ).GetSampleCount();
}

/*-------------------------------------------------------------------------*/

bool
CAbcXformReader::IsConstant( void ) const
{GUCEF_TRACE;

    if ( !m_hasStack || m_valuesIndex < 0 )
        return true;
    return m_xform.GetHeader( (UInt32) m_valuesIndex ).IsConstant();
}

/*-------------------------------------------------------------------------*/

const CAbcTimeSampling&
CAbcXformReader::GetTimeSampling( void ) const
{GUCEF_TRACE;

    return m_xform.GetTimeSampling( (UInt32) m_valuesIndex );
}

/*-------------------------------------------------------------------------*/

bool
CAbcXformReader::GetInheritsTransform( void ) const
{GUCEF_TRACE;

    return m_inheritsTransform;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcXformReader::GetUnknownOperationCount( void ) const
{GUCEF_TRACE;

    return m_unknownOperations;
}

/*-------------------------------------------------------------------------*/

bool
CAbcXformReader::ReadMatrix( UInt64 sample, MATH::TFloat64Matrix4D& matrix ) const
{GUCEF_TRACE;

    matrix = MATH::TFloat64Matrix4D::Identity();
    if ( !m_hasStack || m_valuesIndex < 0 )
        return true;

    GUCEF::vector< Float64 > numbers;
    if ( !m_xform.ReadNumbers( (UInt32) m_valuesIndex, sample, numbers ) )
        return false;

    size_t position = 0;
    for ( size_t o=0; o<m_operations.size(); ++o )
    {
        const UInt32 type = m_operations[ o ] >> 4;
        const UInt32 channels = GetChannelCount( type );
        if ( position + channels > numbers.size() )
            return false;
        const Float64* v = &numbers[ position ];
        position += channels;

        MATH::TFloat64Matrix4D op;
        switch ( type )
        {
            case OPERATION_SCALE :
                op = MATH::TFloat64Matrix4D::Scale( MATH::TFloat64Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] ) );
                break;
            case OPERATION_TRANSLATE :
                op = MATH::TFloat64Matrix4D::Translation( MATH::TFloat64Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] ) );
                break;
            case OPERATION_ROTATE :
            {
                MATH::TFloat64Vector3D axis( v[ 0 ], v[ 1 ], v[ 2 ] );
                MATH::TFloat64Vector3D unitAxis;
                if ( axis.TryNormalize( unitAxis, 1.0e-300 ) )
                    op = MATH::TFloat64Matrix4D::RotationAxisAngle( MATH::TFloat64DirectionVector3D( unitAxis ), MATH::TFloat64Radian( MATH::TFloat64Degree( v[ 3 ] ) ) );
                else
                    op = MATH::TFloat64Matrix4D::Identity();
                break;
            }
            case OPERATION_MATRIX :
                // the numbers are the rows of a matrix for row vectors: read as columns they are the matrix for column vectors
                op = MATH::TFloat64Matrix4D::FromColumnMajor( v );
                break;
            case OPERATION_ROTATEX :
                op = MATH::TFloat64Matrix4D::RotationX( MATH::TFloat64Radian( MATH::TFloat64Degree( v[ 0 ] ) ) );
                break;
            case OPERATION_ROTATEY :
                op = MATH::TFloat64Matrix4D::RotationY( MATH::TFloat64Radian( MATH::TFloat64Degree( v[ 0 ] ) ) );
                break;
            default :
                op = MATH::TFloat64Matrix4D::RotationZ( MATH::TFloat64Radian( MATH::TFloat64Degree( v[ 0 ] ) ) );
                break;
        }
        matrix = matrix * op;
    }
    return true;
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
