/*
 *  assetpluginUNREAL: Reads the per-instance transforms of an instanced static mesh component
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#include "assetpluginUNREAL_CUnrealInstancedMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealInstancedMeshReader::SInstance::SInstance( void )
{GUCEF_TRACE;

    translation[ 0 ] = translation[ 1 ] = translation[ 2 ] = 0.0;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0;
    rotation[ 3 ] = 1.0;
    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The first element size of a bulk array and the number of elements, checked against what is left of the export */
bool
ReadBulkHeader( CUnrealArchiveReader& reader, const char* what, Int32& elementSize, Int32& count, CORE::CString& error )
{GUCEF_TRACE;

    elementSize = reader.ReadInt32();
    count = reader.ReadInt32();
    if ( reader.HasError() )
    {
        error = CORE::CString( "The header of " ) + what + " cannot be read: " + reader.GetError();
        return false;
    }
    if ( elementSize < 0 || count < 0 )
    {
        error = CORE::CString( "The header of " ) + what + " is damaged: element size " + CORE::Int32ToString( elementSize ) + ", count " + CORE::Int32ToString( count );
        return false;
    }
    if ( count > 0 && !reader.CheckCount( (UInt64) count, (UInt64) elementSize, what ) )
    {
        error = CORE::CString( "The count of " ) + what + " (" + CORE::Int32ToString( count ) + " x " + CORE::Int32ToString( elementSize ) + " bytes) lies past the end of the export";
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealInstancedMeshReader::Read( CUnrealPackage& package, UInt32 exportIndex, TInstanceVector& instances, bool& hasData, UInt32& customDataFloats, CORE::CString& error )
{GUCEF_TRACE;

    instances.clear();
    hasData = false;
    customDataFloats = 0;
    error.Clear();

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        error = "The data of the export " + CORE::UInt32ToString( exportIndex ) + " cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "InstancedStaticMeshComponent" ) )
    {
        error = "The properties of the instanced mesh component cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealObjectProperties values( root );
    const Int32 declaredFloats = values.GetInt32( "NumCustomDataFloats", 0 );
    customDataFloats = declaredFloats > 0 ? (UInt32) declaredFloats : 0;

    // The native data starts where the script part of the export ends when the package states that
    const CUnrealVersionContext& versions = package.GetVersions();
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( versions.IsAtLeast( UE5_SCRIPT_SERIALIZATION_OFFSET ) && exportIndex < exports.size() && exports[ exportIndex ].scriptSerializationEndOffset > 0 )
    {
        const UInt64 nativeStart = reader.GetStart() + (UInt64) exports[ exportIndex ].scriptSerializationEndOffset;
        if ( nativeStart > reader.GetPosition() && !reader.Seek( nativeStart ) )
        {
            error = "The script end offset of the export lies outside the export";
            return false;
        }
    }

    const Int32 mainBranch = versions.GetCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion() );
    const Int32 releaseBranch = versions.GetCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion() );
    const Int32 editorVersion = versions.GetCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion() );
    const Int32 renderingVersion = versions.GetCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion() );

    // 1: UObject
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }

    // 2: UActorComponent, modified properties of the construction script
    if ( releaseBranch >= 4 )
    {
        const Int32 ucsCount = reader.ReadInt32();
        if ( ucsCount < 0 || !reader.CheckCount( (UInt64) ucsCount, 28, "UCSModifiedProperties" ) || !reader.Skip( (UInt64) ucsCount * 28 ) )
        {
            error = "The construction script property list of the component is damaged: " + reader.GetError();
            return false;
        }
    }

    // 3: UStaticMeshComponent LODData
    const Int32 lodCount = reader.ReadInt32();
    if ( reader.HasError() || lodCount < 0 || !reader.CheckCount( (UInt64) lodCount, 2, "LODData" ) )
    {
        error = "The LOD data count of the component is damaged: " + reader.GetError();
        return false;
    }
    for ( Int32 lod=0; lod<lodCount; ++lod )
    {
        const UInt8 globalStrip = reader.ReadUInt8();
        const UInt8 classStrip = reader.ReadUInt8();
        if ( 0 == ( globalStrip & 2 ) )
        {
            if ( renderingVersion < 9 )
            {
                error = "LOD " + CORE::Int32ToString( lod ) + " of the component holds legacy light and shadow maps (rendering version " + CORE::Int32ToString( renderingVersion ) + "), which are not supported";
                return false;
            }
            CUnrealGuid mapBuildId;
            reader.ReadGuid( mapBuildId );
        }
        if ( 0 == ( classStrip & 1 ) )
        {
            if ( 0 != reader.ReadUInt8() )
            {
                reader.ReadUInt8();     // strip flags of the colour buffer
                reader.ReadUInt8();
                reader.ReadUInt32();    // stride
                const UInt32 vertexCount = reader.ReadUInt32();
                if ( vertexCount > 0 )
                {
                    Int32 elementSize = 0, count = 0;
                    if ( !ReadBulkHeader( reader, "the vertex colours of a LOD", elementSize, count, error ) || !reader.Skip( (UInt64) elementSize * (UInt64) count ) )
                    {
                        if ( error.IsNULLOrEmpty() )
                            error = "The vertex colours of a LOD are damaged: " + reader.GetError();
                        return false;
                    }
                }
            }
        }
        if ( 0 == ( globalStrip & 1 ) )
        {
            const Int32 painted = reader.ReadInt32();
            const UInt64 paintedBytes = 12 + ( renderingVersion >= 26 ? 16 : 4 ) + 4;
            if ( reader.HasError() || painted < 0 || !reader.CheckCount( (UInt64) painted, paintedBytes, "PaintedVertices" ) || !reader.Skip( (UInt64) painted * paintedBytes ) )
            {
                error = "The painted vertices of a LOD are damaged: " + reader.GetError();
                return false;
            }
        }
        if ( reader.HasError() )
        {
            error = "LOD info " + CORE::Int32ToString( lod ) + " of the component cannot be read: " + reader.GetError();
            return false;
        }
    }

    // 4: UStaticMeshComponent, mesh paint texture data
    if ( mainBranch >= 166 )
    {
        if ( reader.ReadBool32() )
            reader.ReadInt32();
    }

    // 5: ISM, render data of cooked packages
    if ( editorVersion >= 24 || mainBranch >= 11 )
    {
        if ( reader.ReadBool32() )
        {
            error = "The component holds cooked instance render data, which is not supported";
            return false;
        }
    }

    // 6: ISM, the instance data is left out when the component is an inherited one
    if ( mainBranch >= 115 )
    {
        if ( !reader.ReadBool32() )
        {
            if ( reader.HasError() )
            {
                error = "The instance data flag cannot be read: " + reader.GetError();
                return false;
            }
            return true;
        }
    }

    // 7: PerInstanceSMData
    Int32 elementSize = 0, count = 0;
    if ( !ReadBulkHeader( reader, "PerInstanceSMData", elementSize, count, error ) )
        return false;
    if ( 128 != elementSize && 64 != elementSize && 80 != elementSize )
    {
        error = "The instance element size " + CORE::Int32ToString( elementSize ) + " is not known (128, 80 and 64 are)";
        return false;
    }
    instances.reserve( (size_t) count );
    for ( Int32 i=0; i<count; ++i )
    {
        Float64 m[ 16 ];
        if ( 128 == elementSize )
        {
            for ( UInt32 c=0; c<16; ++c )
                m[ c ] = reader.ReadFloat64();
        }
        else
        {
            for ( UInt32 c=0; c<16; ++c )
                m[ c ] = (Float64) reader.ReadFloat32();
            if ( 80 == elementSize )
                reader.Skip( 16 );  // light map and shadow map UV bias
        }
        if ( reader.HasError() )
        {
            instances.clear();
            error = "Instance " + CORE::Int32ToString( i ) + " cannot be read: " + reader.GetError();
            return false;
        }
        SInstance instance;
        MatrixToTransform( m, instance );
        instances.push_back( instance );
    }
    hasData = true;

    // 8: PerInstanceSMCustomData, counted only
    if ( renderingVersion >= 40 && reader.GetRemaining() >= 8 )
    {
        Int32 customSize = 0, customCount = 0;
        if ( !ReadBulkHeader( reader, "PerInstanceSMCustomData", customSize, customCount, error ) )
        {
            instances.clear();
            hasData = false;
            return false;
        }
        if ( customCount > 0 && 0 == customDataFloats )
            customDataFloats = (UInt32) ( customCount / ( count > 0 ? count : 1 ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealInstancedMeshReader::MatrixToTransform( const Float64 m[ 16 ], SInstance& out )
{GUCEF_TRACE;

    out = SInstance();
    out.translation[ 0 ] = m[ 12 ];
    out.translation[ 1 ] = m[ 13 ];
    out.translation[ 2 ] = m[ 14 ];

    Float64 scale[ 3 ];
    for ( UInt32 row=0; row<3; ++row )
        scale[ row ] = MATH::TFloat64Vector3D( m[ row*4 ], m[ row*4+1 ], m[ row*4+2 ] ).GetLength();

    const Float64 det = m[ 0 ] * ( m[ 5 ] * m[ 10 ] - m[ 6 ] * m[ 9 ] )
                      - m[ 1 ] * ( m[ 4 ] * m[ 10 ] - m[ 6 ] * m[ 8 ] )
                      + m[ 2 ] * ( m[ 4 ] * m[ 9 ] - m[ 5 ] * m[ 8 ] );
    if ( det < 0.0 )
        scale[ 0 ] = -scale[ 0 ];

    // the axes of the rows of the matrix without their scale are the columns of the rotation
    MATH::TFloat64Vector3D axes[ 3 ];
    for ( UInt32 j=0; j<3; ++j )
    {
        if ( 0.0 != scale[ j ] )
            axes[ j ] = MATH::TFloat64Vector3D( m[ j*4 ] / scale[ j ], m[ j*4+1 ] / scale[ j ], m[ j*4+2 ] / scale[ j ] );
        else
            axes[ j ] = MATH::TFloat64Vector3D( 0 == j ? 1.0 : 0.0, 1 == j ? 1.0 : 0.0, 2 == j ? 1.0 : 0.0 );
    }
    const MATH::TFloat64Quaternion rotation = MATH::TFloat64Matrix3D::FromColumns( axes[ 0 ], axes[ 1 ], axes[ 2 ] ).ToQuaternion();
    out.rotation[ 0 ] = rotation.x;
    out.rotation[ 1 ] = rotation.y;
    out.rotation[ 2 ] = rotation.z;
    out.rotation[ 3 ] = rotation.w;
    for ( UInt32 c=0; c<3; ++c )
        out.scale[ c ] = scale[ c ];
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
