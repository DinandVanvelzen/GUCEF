/*
 *  assetpluginUNREAL: reads groom assets (GroomAsset): the hair group settings and the strands of the hair description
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a GroomAsset: the tagged properties (per hair group: info, rendering, physics, interpolation, LOD settings,
 *  cards and helmet mesh sources, materials) and the hair description of the editor data.
 *
 *  The native data after the properties is 7 bytes (00 00 00 00 00 00 01 in every groom of the store; other bytes are
 *  refused, naming them) and an editor bulk data record of the payload: an FCompressedBuffer (Oodle through the
 *  provider) that holds the FHairDescription. Its layout, all little endian:
 *
 *    i32 vertexCount, i32 strandCount, then three attribute sets (vertex, strand, groom), each:
 *      i32 elementCount, i32 attributeCount, per attribute:
 *        string name, u32 type (0 vec4, 1 vec3, 2 vec2, 3 float, 4 int32, 5 bool, 6 name), u32 values per element,
 *        u32 elementCount, u32 blockCount, per block: u32 values per element, u32 bytes per value (not for names),
 *        u32 valueCount, the values (strings for names); then the default value (a name as a string, a bool as 32
 *        bits) and u32 flags.
 *
 *  Attributes read: vertex position (vec3), groom_width (float), groom_color (vec3); strand vertexcount (int32),
 *  groom_group_id (int32), groom_group_name (name), groom_guide (int32), groom_root_uv (vec2), groom_basis_type and
 *  groom_curve_type (name). Every other attribute is listed by name (GetIgnoredAttributes). Sizes are checked against
 *  the remaining bytes before anything is allocated; the payload must be consumed to its end.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealGroomReader
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    CUnrealGroomReader( void );

    /**
     *  Reads the groom export and its hair description. 'cancellation' (optional) ends a long decompression. False with
     *  the reason in 'error'; IsProviderMissing() tells a payload that needs Oodle without a provider.
     */
    bool Read( CUnrealPackage& package, UInt32 exportIndex, CIUnrealOodleProvider* provider, const ASSETCONVERTER::CConversionReport* cancellation, CORE::CString& error );

    /** Reads a hair description payload (decompressed); used by Read, public for tests */
    bool ReadHairDescription( const void* bytes, UInt64 size, CORE::CString& error );

    bool IsProviderMissing( void ) const;

    const CORE::CString& GetName( void ) const;

    /** The tagged properties of the groom export (paths as CUnrealObjectProperties: "HairGroupsLOD/0/LODs/2/ScreenSize") */
    const CORE::CDataNode& GetProperties( void ) const;

    UInt32 GetVertexCount( void ) const;
    UInt32 GetStrandCount( void ) const;

    /** Per vertex: 3 floats position (centimetres, Unreal axes), 1 float width (empty: no attribute), 3 floats colour (empty: no attribute) */
    const TFloatVector& GetPositions( void ) const;
    const TFloatVector& GetWidths( void ) const;
    const TFloatVector& GetColours( void ) const;

    /** Per strand: vertex count, group id, guide flag (0/1), 2 floats root UV (empty: no attribute); group names per strand (empty: none) */
    const TInt32Vector& GetStrandVertexCounts( void ) const;
    const TInt32Vector& GetStrandGroupIds( void ) const;
    const TInt32Vector& GetStrandGuides( void ) const;
    const TFloatVector& GetRootUVs( void ) const;
    const CORE::CString::StringVector& GetStrandGroupNames( void ) const;

    /** The distinct curve basis and curve type names of the strands ("NoBasis", "BezierBasis"; "Linear", "VariableOrder") */
    const CORE::CString::StringSet& GetBasisTypes( void ) const;
    const CORE::CString::StringSet& GetCurveTypes( void ) const;

    /** "<set>/<name>" of the attributes that are not read */
    const CORE::CString::StringVector& GetIgnoredAttributes( void ) const;

    private:

    /** The values of one attribute as the payload stores them; on-disk record of the hair description */
    class SAttribute
    {
        public:

        CORE::CString name;
        UInt32 type;
        UInt32 valuesPerElement;
        UInt32 bytesPerValue;
        UInt32 valueCount;
        CORE::CDynamicBuffer values;
        CORE::CString::StringVector names;
    };

    bool TakeAttribute( const CORE::CString& set, UInt32 elementCount, SAttribute& attribute, CORE::CString& error );

    CORE::CString m_name;
    CORE::CDataNode m_properties;
    bool m_providerMissing;
    UInt32 m_vertexCount;
    UInt32 m_strandCount;
    TFloatVector m_positions;
    TFloatVector m_widths;
    TFloatVector m_colours;
    TInt32Vector m_vertexCounts;
    TInt32Vector m_groupIds;
    TInt32Vector m_guides;
    TFloatVector m_rootUVs;
    CORE::CString::StringVector m_groupNames;
    CORE::CString::StringSet m_basisTypes;
    CORE::CString::StringSet m_curveTypes;
    CORE::CString::StringVector m_ignored;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H ? */
