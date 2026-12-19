/*
 *  assetpluginMAX: the transform controllers of a node of a 3ds Max file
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

#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#include "assetpluginMAX_Ids.h"

#include "assetpluginMAX_CMaxControllerReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "max";

/** The chunks that a Bezier controller without keys holds; any other chunk can hold animation keys */
static const UInt16 FixedValueChunks[] =
{
    ChunkReferenceList, ChunkReferenceSlots, ChunkControllerValue, ChunkControllerScaleValue, 0x204B, 0x2500, 0x2532, 0x2533, 0x2534, 0x2535, 0x3002, 0x3003, 0x3005
};

bool
IsFixedValueChunk( UInt16 id )
{GUCEF_TRACE;

    for ( size_t c=0; c<sizeof( FixedValueChunks ) / sizeof( FixedValueChunks[ 0 ] ); ++c )
        if ( FixedValueChunks[ c ] == id )
            return true;
    return false;
}

bool
IsIdentityQuaternion( const Float32* q )
{GUCEF_TRACE;

    return 0.0f == q[ 0 ] && 0.0f == q[ 1 ] && 0.0f == q[ 2 ] && 1.0f == q[ 3 ];
}

}

/*-------------------------------------------------------------------------*/

CMaxControllerReader::CMaxControllerReader( const CMaxScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaxControllerReader::ReportUnread( Int32 object, const CORE::CString& subject, const char* what ) const
{GUCEF_TRACE;

    const CMaxClass* objectClass = object >= 0 ? m_scene.GetObjectClass( (UInt32) object ) : GUCEF_NULL;
    m_report.AddApproximation( SourceName, subject, CORE::CString( what ) + " of the class \"" + ( GUCEF_NULL != objectClass ? objectClass->name : CORE::CString( "unknown" ) ) +
                               "\" is not read: the identity is used" );
}

/*-------------------------------------------------------------------------*/

bool
CMaxControllerReader::ReadFloatController( Int32 object, const CORE::CString& subject, Float32& value ) const
{GUCEF_TRACE;

    value = 0.0f;
    if ( object < 0 || !m_scene.IsObjectOfFamily( object, SuperClassFloatController, ClassBezierFloatA ) )
    {
        ReportUnread( object, subject, "a float controller" );
        return false;
    }
    const CMaxChunkTree& tree = m_scene.GetTree();
    const Int32 chunk = m_scene.FindObjectChunk( (UInt32) object, ChunkControllerValue );
    if ( chunk < 0 || !tree.ReadFloat32( (UInt32) chunk, 0, value ) )
    {
        ReportUnread( object, subject, "a float controller without a value" );
        return false;
    }

    // chunks that are not those of a controller with a fixed value: the keys of an animation
    const CMaxChunk::TChunkIndexVector& children = tree.GetChunk( (UInt32) m_scene.GetObjectChunk( (UInt32) object ) ).GetChildren();
    for ( size_t c=0; c<children.size(); ++c )
    {
        if ( !IsFixedValueChunk( tree.GetChunk( children[ c ] ).GetId() ) )
        {
            m_report.AddApproximation( SourceName, subject, "the animation keys of a Bezier Float controller are not read: its fixed value is used" );
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaxControllerReader::ReadPosition( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const
{GUCEF_TRACE;

    if ( object < 0 )
        return;
    if ( !m_scene.IsObjectOfFamily( object, SuperClassPositionController, ClassPositionXyzA ) )
    {
        ReportUnread( object, subject, "the position controller" );
        return;
    }
    Float32 values[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( UInt32 axis=0; axis<3; ++axis )
        ReadFloatController( m_scene.GetReference( (UInt32) object, axis ), subject, values[ axis ] );
    transform.position = MATH::TFloat32Transform3D::TPositionVector( values[ 0 ], values[ 1 ], values[ 2 ] );
}

/*-------------------------------------------------------------------------*/

void
CMaxControllerReader::ReadRotation( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const
{GUCEF_TRACE;

    if ( object < 0 )
        return;
    if ( !m_scene.IsObjectOfFamily( object, SuperClassRotationController, ClassEulerXyzA ) )
    {
        ReportUnread( object, subject, "the rotation controller" );
        return;
    }
    Float32 angles[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( UInt32 axis=0; axis<3; ++axis )
        ReadFloatController( m_scene.GetReference( (UInt32) object, axis ), subject, angles[ axis ] );
    // the angles are in radians, about the x, y and z axis in that order
    const MATH::CTRadian< Float32 > angleX( angles[ 0 ] );
    const MATH::CTRadian< Float32 > angleY( angles[ 1 ] );
    const MATH::CTRadian< Float32 > angleZ( angles[ 2 ] );
    const MATH::CTEulerAngles< Float32 > euler( angleX, angleY, angleZ, MATH::EULERORDER_XYZ, MATH::EULERFRAME_EXTRINSIC );
    transform.rotation = euler.ToQuaternion();
}

/*-------------------------------------------------------------------------*/

void
CMaxControllerReader::ReadScale( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const
{GUCEF_TRACE;

    if ( object < 0 )
        return;
    const CMaxChunkTree& tree = m_scene.GetTree();
    Float32 values[ 7 ] = { 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    const Int32 chunk = m_scene.FindObjectChunk( (UInt32) object, ChunkControllerScaleValue );
    if ( !m_scene.IsObjectOfFamily( object, SuperClassScaleController, ClassBezierScaleA ) || chunk < 0 || !tree.ReadFloat32s( (UInt32) chunk, 0, 7, values ) )
    {
        ReportUnread( object, subject, "the scale controller" );
        return;
    }
    transform.scale.x = values[ 0 ];
    transform.scale.y = values[ 1 ];
    transform.scale.z = values[ 2 ];
    if ( !IsIdentityQuaternion( values + 3 ) )
        m_report.AddApproximation( SourceName, subject, "the scale is along rotated axes: the axes are not applied" );
}

/*-------------------------------------------------------------------------*/

void
CMaxControllerReader::ReadNodeTransform( UInt32 nodeObject, const CORE::CString& nodeName, MATH::TFloat32Transform3D& transform ) const
{GUCEF_TRACE;

    transform = MATH::TFloat32Transform3D();
    const Int32 controller = m_scene.GetReference( nodeObject, NodeSlotTransform );
    if ( controller < 0 )
        return;
    if ( !m_scene.IsObjectOfFamily( controller, SuperClassPrsController, ClassPrsControllerA ) )
    {
        ReportUnread( controller, nodeName, "the transform controller" );
        return;
    }
    ReadPosition( m_scene.GetReference( (UInt32) controller, 0 ), nodeName, transform );
    ReadRotation( m_scene.GetReference( (UInt32) controller, 1 ), nodeName, transform );
    ReadScale( m_scene.GetReference( (UInt32) controller, 2 ), nodeName, transform );
}

/*-------------------------------------------------------------------------*/

bool
CMaxControllerReader::ReadObjectOffset( UInt32 nodeObject, const CORE::CString& nodeName, MATH::TFloat32Transform3D& offset ) const
{GUCEF_TRACE;

    offset = MATH::TFloat32Transform3D();
    const CMaxChunkTree& tree = m_scene.GetTree();
    Float32 values[ 7 ];
    bool isIdentity = true;

    const Int32 position = m_scene.FindObjectChunk( nodeObject, ChunkNodeOffsetPosition );
    if ( position >= 0 && tree.ReadFloat32s( (UInt32) position, 0, 3, values ) )
    {
        offset.position = MATH::TFloat32Transform3D::TPositionVector( values[ 0 ], values[ 1 ], values[ 2 ] );
        isIdentity = isIdentity && 0.0f == values[ 0 ] && 0.0f == values[ 1 ] && 0.0f == values[ 2 ];
    }
    const Int32 rotation = m_scene.FindObjectChunk( nodeObject, ChunkNodeOffsetRotation );
    if ( rotation >= 0 && tree.ReadFloat32s( (UInt32) rotation, 0, 4, values ) )
    {
        offset.rotation.x = values[ 0 ];
        offset.rotation.y = values[ 1 ];
        offset.rotation.z = values[ 2 ];
        offset.rotation.w = values[ 3 ];
        if ( !IsIdentityQuaternion( values ) )
        {
            isIdentity = false;
            m_report.AddApproximation( SourceName, nodeName, "the rotation of the object offset is taken as stored; its sense is not verified against a file" );
        }
    }
    const Int32 scale = m_scene.FindObjectChunk( nodeObject, ChunkNodeOffsetScale );
    if ( scale >= 0 && tree.ReadFloat32s( (UInt32) scale, 0, 7, values ) )
    {
        offset.scale.x = values[ 0 ];
        offset.scale.y = values[ 1 ];
        offset.scale.z = values[ 2 ];
        isIdentity = isIdentity && 1.0f == values[ 0 ] && 1.0f == values[ 1 ] && 1.0f == values[ 2 ];
        if ( !IsIdentityQuaternion( values + 3 ) )
            m_report.AddApproximation( SourceName, nodeName, "the scale of the object offset is along rotated axes: the axes are not applied" );
    }
    return !isIdentity;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
