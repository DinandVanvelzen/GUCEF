/*
 *  assetpluginUNREAL: Reads a BodySetup or SkeletalBodySetup export of an editor package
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

#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#include "assetpluginUNREAL_CUnrealBodySetupReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes of a packed array node, empty when the node is not packed */
bool
GetPackedBytes( const CORE::CDataNode* node, const UInt8*& data, UInt32& size, UInt32& count, UInt32& elementBytes )
{GUCEF_TRACE;

    data = GUCEF_NULL;
    size = 0;
    count = 0;
    elementBytes = 0;
    if ( GUCEF_NULL == node || !node->GetAttributeValue( "packed" ).AsBool( false, true ) )
        return false;
    const CORE::CVariant& value = node->GetValue();
    data = static_cast< const UInt8* >( value.AsVoidPtr() );
    size = value.ByteSize( false );
    count = node->GetAttributeValue( "count" ).AsUInt32( 0, true );
    elementBytes = node->GetAttributeValue( "elementBytes" ).AsUInt32( 0, true );
    return GUCEF_NULL != data && count > 0 && elementBytes > 0 && (UInt64) count * elementBytes <= size;
}

/*-------------------------------------------------------------------------*/

/** The vectors of an array of Vector structs, packed (single or double precision) or as elements; false when the layout is not known */
bool
ReadVectorArray( const CORE::CDataNode* array, GUCEF::vector< Float64 >& out )
{GUCEF_TRACE;

    out.clear();
    if ( GUCEF_NULL == array )
        return true;
    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0, count = 0, elementBytes = 0;
    if ( array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        if ( !GetPackedBytes( array, data, size, count, elementBytes ) )
            return 0 == array->GetAttributeValue( "count" ).AsUInt32( 0, true );
        if ( 12 != elementBytes && 24 != elementBytes )
            return false;
        out.reserve( (size_t) count * 3 );
        for ( UInt32 i=0; i<count; ++i )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( 12 == elementBytes )
                {
                    Float32 value = 0.0f;
                    memcpy( &value, data + (size_t) i * 12 + c * 4, 4 );
                    out.push_back( value );
                }
                else
                {
                    Float64 value = 0.0;
                    memcpy( &value, data + (size_t) i * 24 + c * 8, 8 );
                    out.push_back( value );
                }
            }
        }
        return true;
    }
    for ( const CORE::CDataNode* element = array->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        out.push_back( element->GetAttributeValue( "x" ).AsFloat64( 0.0, true ) );
        out.push_back( element->GetAttributeValue( "y" ).AsFloat64( 0.0, true ) );
        out.push_back( element->GetAttributeValue( "z" ).AsFloat64( 0.0, true ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The values of an array of 32 bit integers, packed or as elements */
bool
ReadIndexArray( const CORE::CDataNode* array, GUCEF::vector< UInt32 >& out )
{GUCEF_TRACE;

    out.clear();
    if ( GUCEF_NULL == array )
        return true;
    if ( array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0, count = 0, elementBytes = 0;
        if ( !GetPackedBytes( array, data, size, count, elementBytes ) )
            return 0 == array->GetAttributeValue( "count" ).AsUInt32( 0, true );
        if ( 4 != elementBytes )
            return false;
        out.reserve( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 value = 0;
            memcpy( &value, data + (size_t) i * 4, 4 );
            out.push_back( value );
        }
        return true;
    }
    for ( const CORE::CDataNode* element = array->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        out.push_back( (UInt32) element->GetValue().AsInt32( 0, true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The ECollisionEnabled of an element from its enumerator name or its number; -1 when not stated */
Int32
ReadCollisionEnabled( const CUnrealObjectProperties& p, const CORE::CString& path )
{GUCEF_TRACE;

    if ( !p.Has( path ) )
        return -1;
    const CORE::CString text = p.GetString( path );
    if ( text.HasSubstr( "NoCollision" ) >= 0 ) return 0;
    if ( text.HasSubstr( "QueryAndPhysics" ) >= 0 ) return 3;
    if ( text.HasSubstr( "QueryOnly" ) >= 0 ) return 1;
    if ( text.HasSubstr( "PhysicsOnly" ) >= 0 ) return 2;
    if ( text.HasSubstr( "ProbeOnly" ) >= 0 ) return 4;
    if ( text.HasSubstr( "QueryAndProbe" ) >= 0 ) return 5;
    return p.GetInt32( path, -1 );
}

/*-------------------------------------------------------------------------*/

/** The orientation of an element: the Rotator of the newer releases or the Quat of the older ones */
void
ReadElementRotation( const CUnrealObjectProperties& p, const CORE::CString& base, Float64 quat[ 4 ] )
{GUCEF_TRACE;

    if ( p.Has( base + "/Rotation" ) )
    {
        CUnrealTransformMath::ReadRotatorAsQuat( p, base + "/Rotation", quat );
        return;
    }
    if ( p.Has( base + "/Orientation" ) )
    {
        const CORE::CString path = base + "/Orientation";
        quat[ 0 ] = p.GetComponent( path, "x", 0.0 );
        quat[ 1 ] = p.GetComponent( path, "y", 0.0 );
        quat[ 2 ] = p.GetComponent( path, "z", 0.0 );
        quat[ 3 ] = p.GetComponent( path, "w", 1.0 );
        return;
    }
    quat[ 0 ] = 0.0; quat[ 1 ] = 0.0; quat[ 2 ] = 0.0; quat[ 3 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

/** The members every element of the aggregate has */
void
ReadElementCommon( const CUnrealObjectProperties& p, const CORE::CString& base, CUnrealBodySetup::SShape& shape )
{GUCEF_TRACE;

    shape.name = p.GetString( base + "/Name" );
    if ( shape.name == "None" )
        shape.name = CORE::CString();
    shape.collisionEnabled = ReadCollisionEnabled( p, base + "/CollisionEnabled" );
    CUnrealTransformMath::ReadVector( p, base + "/Center", shape.center, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ElementPath( const CORE::CString& list, UInt32 index )
{GUCEF_TRACE;

    return "AggGeom/" + list + "/" + CORE::UInt32ToString( index );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealBodySetupReader::CUnrealBodySetupReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealBodySetupReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealBodySetup& out )
{GUCEF_TRACE;

    out.Clear();
    m_notes.clear();
    m_error = CORE::CString();

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    CUnrealObjectProperties p( *root );

    out.boneName = p.GetString( "BoneName" );
    if ( out.boneName == "None" )
        out.boneName = CORE::CString();

    // the trace flag and the physics type are enumerators ("CTF_UseComplexAsSimple", "ECollisionTraceFlag::CTF_UseComplexAsSimple") or numbers
    if ( p.Has( "CollisionTraceFlag" ) )
    {
        const CORE::CString flag = p.GetString( "CollisionTraceFlag" );
        if ( flag.HasSubstr( "UseComplexAsSimple" ) >= 0 ) out.collisionTraceFlag = 3;
        else if ( flag.HasSubstr( "UseSimpleAsComplex" ) >= 0 ) out.collisionTraceFlag = 2;
        else if ( flag.HasSubstr( "UseSimpleAndComplex" ) >= 0 ) out.collisionTraceFlag = 1;
        else if ( flag.HasSubstr( "UseDefault" ) >= 0 ) out.collisionTraceFlag = 0;
        else out.collisionTraceFlag = p.GetInt32( "CollisionTraceFlag", 0 );
    }
    if ( p.Has( "PhysicsType" ) )
    {
        const CORE::CString type = p.GetString( "PhysicsType" );
        if ( type.HasSubstr( "Kinematic" ) >= 0 ) out.physicsType = 1;
        else if ( type.HasSubstr( "Simulated" ) >= 0 ) out.physicsType = 2;
        else if ( type.HasSubstr( "Default" ) >= 0 ) out.physicsType = 0;
        else out.physicsType = p.GetInt32( "PhysicsType", 0 );
    }
    out.collisionProfile = p.GetString( "DefaultInstance/CollisionProfileName" );
    if ( out.collisionProfile == "None" )
        out.collisionProfile = CORE::CString();

    // the material of the body instance overrides the material of the setup
    out.physMaterial = p.GetInt32( "DefaultInstance/PhysMaterialOverride", 0 ) != 0 ? p.GetString( "DefaultInstance/PhysMaterialOverride" ) : CORE::CString();
    if ( out.physMaterial.IsNULLOrEmpty() && p.GetInt32( "PhysMaterial", 0 ) != 0 )
        out.physMaterial = p.GetString( "PhysMaterial" );
    if ( out.physMaterial == "None" )
        out.physMaterial = CORE::CString();

    UInt32 count = p.GetCount( "AggGeom/SphereElems" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = ElementPath( "SphereElems", i );
        CUnrealBodySetup::SShape shape;
        shape.kind = CUnrealBodySetup::SHAPE_SPHERE;
        ReadElementCommon( p, base, shape );
        shape.radius = p.GetDouble( base + "/Radius", 0.0 );
        out.shapes.push_back( shape );
    }

    count = p.GetCount( "AggGeom/BoxElems" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = ElementPath( "BoxElems", i );
        CUnrealBodySetup::SShape shape;
        shape.kind = CUnrealBodySetup::SHAPE_BOX;
        ReadElementCommon( p, base, shape );
        ReadElementRotation( p, base, shape.quat );
        shape.halfExtents[ 0 ] = 0.5 * p.GetDouble( base + "/X", 0.0 );
        shape.halfExtents[ 1 ] = 0.5 * p.GetDouble( base + "/Y", 0.0 );
        shape.halfExtents[ 2 ] = 0.5 * p.GetDouble( base + "/Z", 0.0 );
        out.shapes.push_back( shape );
    }

    count = p.GetCount( "AggGeom/SphylElems" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = ElementPath( "SphylElems", i );
        CUnrealBodySetup::SShape shape;
        shape.kind = CUnrealBodySetup::SHAPE_CAPSULE;
        ReadElementCommon( p, base, shape );
        ReadElementRotation( p, base, shape.quat );
        shape.radius = p.GetDouble( base + "/Radius", 0.0 );
        shape.length = p.GetDouble( base + "/Length", 0.0 );
        out.shapes.push_back( shape );
    }

    count = p.GetCount( "AggGeom/TaperedCapsuleElems" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = ElementPath( "TaperedCapsuleElems", i );
        CUnrealBodySetup::SShape shape;
        shape.kind = CUnrealBodySetup::SHAPE_TAPEREDCAPSULE;
        ReadElementCommon( p, base, shape );
        ReadElementRotation( p, base, shape.quat );
        shape.radius = p.GetDouble( base + "/Radius0", 0.0 );
        shape.radius1 = p.GetDouble( base + "/Radius1", 0.0 );
        shape.length = p.GetDouble( base + "/Length", 0.0 );
        out.shapes.push_back( shape );
    }

    count = p.GetCount( "AggGeom/ConvexElems" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = ElementPath( "ConvexElems", i );
        CUnrealBodySetup::SShape shape;
        shape.kind = CUnrealBodySetup::SHAPE_CONVEX;
        shape.name = p.GetString( base + "/Name" );
        if ( shape.name == "None" )
            shape.name = CORE::CString();
        shape.collisionEnabled = ReadCollisionEnabled( p, base + "/CollisionEnabled" );
        if ( !ReadVectorArray( p.Find( base + "/VertexData" ), shape.vertices ) )
        {
            m_notes.push_back( "Convex element " + CORE::UInt32ToString( i ) + " has vertex data of a layout that is not known: it is left out" );
            continue;
        }
        if ( !ReadIndexArray( p.Find( base + "/IndexData" ), shape.indices ) )
        {
            m_notes.push_back( "Convex element " + CORE::UInt32ToString( i ) + " has index data of a layout that is not known: the hull of its vertices is used" );
            shape.indices.clear();
        }
        // the transform of the element: rotation (x, y, z, w), translation, scale
        const CORE::CString transform = base + "/Transform";
        if ( p.Has( transform ) )
        {
            shape.convexQuat[ 0 ] = p.GetComponent( transform + "/rotation", "x", 0.0 );
            shape.convexQuat[ 1 ] = p.GetComponent( transform + "/rotation", "y", 0.0 );
            shape.convexQuat[ 2 ] = p.GetComponent( transform + "/rotation", "z", 0.0 );
            shape.convexQuat[ 3 ] = p.GetComponent( transform + "/rotation", "w", 1.0 );
            shape.convexTranslation[ 0 ] = p.GetComponent( transform + "/translation", "x", 0.0 );
            shape.convexTranslation[ 1 ] = p.GetComponent( transform + "/translation", "y", 0.0 );
            shape.convexTranslation[ 2 ] = p.GetComponent( transform + "/translation", "z", 0.0 );
            shape.convexScale[ 0 ] = p.GetComponent( transform + "/scale3D", "x", 1.0 );
            shape.convexScale[ 1 ] = p.GetComponent( transform + "/scale3D", "y", 1.0 );
            shape.convexScale[ 2 ] = p.GetComponent( transform + "/scale3D", "z", 1.0 );
        }
        out.shapes.push_back( shape );
    }

    const UInt32 levelSets = p.GetCount( "AggGeom/LevelSetElems" ) + p.GetCount( "AggGeom/SkinnedLevelSetElems" );
    if ( levelSets > 0 )
        m_notes.push_back( CORE::UInt32ToString( levelSets ) + " level set elements are not converted" );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealBodySetupReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealBodySetupReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
