/*
 *  pluginglueOGRE: The arrays of the baked lighting of a scene: light probe fields and per instance lightmap biases, the
 *  data of a ".gupprobes" file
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The arrays of the baked lighting of a scene (CBakedLightingDefinition addresses them by byte offset and length).
 *  Stored as ".gupprobes", a binary file with little endian numbers:
 *
 *    char[ 4 ] "GUPP"; UInt32 version (1); then blocks up to the end of the file:
 *    block: UInt32 kind, UInt32 byteLength (of the payload), payload
 *
 *    probe field payload: UInt32 shEncoding; Float32 basis[ 9 ] (row major, source frame to scene frame); then by kind
 *      tetrahedra (1): UInt32 n; Float32 positions[ 3n ], sh[ 27n ]; UInt32 cells; Int32 cell[ 8 cells ] (4 probe
 *                      indices, the 4th -1 for an outer cell of 3 hull probes, then the 4 neighbour cells opposite
 *                      each index, -1 none); UInt32 rays (0 or n); Float32 hullRays[ 3 rays ]
 *      samples (2):    UInt32 n; Float32 positions[ 3n ], sh[ 27n ], radii[ n ]
 *      grid (3):       Int32 dims[ 3 ]; Float32 boundsMin[ 3 ], boundsMax[ 3 ]; Float32 sh[ 27 dims0 dims1 dims2 ] (x fastest)
 *      bricks (4):     Int32 indirectionDims[ 3 ], brickSize, brickDataDims[ 3 ]; Float32 boundsMin[ 3 ], boundsMax[ 3 ]
 *                      (scene units, axis aligned in the source frame); UInt32 layers; per layer UInt32 id, UInt32
 *                      byteLength, the texels as the source stored them (x fastest, then y, then z)
 *    instance biases payload (5): UInt32 count; Float32 biases[ count ] (4 per instance: lightmap uv bias xy, shadow uv bias xy)
 *
 *  Positions are scene units in the scene frame; the coefficients are in the source frame that 'basis' maps to the scene.
 *  A file is read in one go and not trusted: every count is checked against the bytes that are left. Blocks of an unknown
 *  kind are skipped.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CBakedLightingData
{
    public:

    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;         /**< "gupprobes" */

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    enum EBlockKind
    {
        BLOCKKIND_TETRAHEDRA = 1        ,
        BLOCKKIND_SAMPLES = 2           ,
        BLOCKKIND_GRID = 3              ,
        BLOCKKIND_BRICKS = 4            ,
        BLOCKKIND_INSTANCEBIASES = 5
    };

    /** What the 27 coefficients of a probe (red 9, green 9, blue 9, each in the order of CSphericalHarmonicsL2) mean */
    enum EShEncoding
    {
        SHENCODING_RADIANCE = 0         ,   /**< radiance in the basis of CSphericalHarmonicsL2 (GUCEF bakes) */
        SHENCODING_IRRADIANCE_POLYNOMIAL,   /**< Unity: E / pi( n ) = c0 + c1 y + c2 z + c3 x + c4 xy + c5 yz + c6 ( 3zz - 1 ) + c7 xz + c8 ( xx - yy ) */
        SHENCODING_UNREAL               ,   /**< Unreal: radiance in the basis of SHBasisFunction3 (the odd functions 1, 3, 5, 7 negated) */

        SHENCODING_COUNT
    };

    /** The layers of a volumetric lightmap, in the order of their ids */
    enum EVolumeLayer
    {
        VOLUMELAYER_INDIRECTION = 0     ,   /**< RGBA8 unsigned per indirection cell: brick xyz in the atlas, w the cells per brick */
        VOLUMELAYER_AMBIENT             ,   /**< R11G11B10 float per atlas texel: the band 0 coefficient per colour */
        VOLUMELAYER_SH0_RED             ,   /**< RGBA8 unorm: the coefficients 1 ... 4 of red, normalised by the ambient */
        VOLUMELAYER_SH1_RED             ,   /**< RGBA8 unorm: the coefficients 5 ... 8 of red */
        VOLUMELAYER_SH0_GREEN           ,
        VOLUMELAYER_SH1_GREEN           ,
        VOLUMELAYER_SH0_BLUE            ,
        VOLUMELAYER_SH1_BLUE            ,
        VOLUMELAYER_SKY_BENT_NORMAL     ,   /**< RGBA8 unorm, optional */
        VOLUMELAYER_DIRECTIONAL_SHADOWING,  /**< G8 unorm, optional */

        VOLUMELAYER_COUNT
    };

    /** One light probe field */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CProbeField
    {
        public:

        EBlockKind kind;
        EShEncoding shEncoding;
        Float32 basis[ 9 ];
        TFloatVector positions;
        TFloatVector sh;
        TInt32Vector cells;
        TFloatVector hullRays;
        TFloatVector radii;
        Int32 gridDims[ 3 ];
        Float32 boundsMin[ 3 ];
        Float32 boundsMax[ 3 ];
        Int32 indirectionDims[ 3 ];
        Int32 brickSize;
        Int32 brickDataDims[ 3 ];
        CORE::CDynamicBuffer layers[ VOLUMELAYER_COUNT ];   /**< an empty buffer: the layer is not there */

        CProbeField( void );

        /** The number of probes (tetrahedra, samples, grid) or atlas texels (bricks) */
        UInt32 GetProbeCount( void ) const;

        /** The byte length a layer of the bricks must have */
        UInt32 GetExpectedLayerLength( EVolumeLayer layer ) const;

        /** Whether the arrays are consistent with the kind and the counts; 'problem' says what is not */
        bool Validate( CORE::CString& problem ) const;
    };
    typedef GUCEF::vector< CProbeField > TProbeFieldVector;
    typedef GUCEF::vector< TFloatVector > TFloatVectorVector;

    /** Where a block is in the file: the offset of its kind and the length of the whole block, header included */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CBlockLocation
    {
        public:

        UInt32 offset;
        UInt32 length;

        CBlockLocation( void );
    };
    typedef GUCEF::vector< CBlockLocation > TBlockLocationVector;

    TProbeFieldVector fields;
    TFloatVectorVector instanceBiases;      /**< per batch with biases: 4 floats per instance */

    CBakedLightingData( void );

    /** The locations the blocks get when the file is written: the fields first, then the instance biases, in the order of the vectors */
    void GetBlockLocations( TBlockLocationVector& fieldBlocks, TBlockLocationVector& biasBlocks ) const;

    /**
     *  The index of the field whose block starts at 'offset': in the file that Load() read, or else in the file that Save()
     *  writes; -1 when none does
     */
    Int32 FindFieldAt( UInt32 offset ) const;

    /** The index of the instance biases whose block starts at 'offset', as FindFieldAt(); -1 when none does */
    Int32 FindInstanceBiasesAt( UInt32 offset ) const;

    /** Writes the file; false when a field is not valid or a part could not be written */
    bool Save( CORE::CIOAccess& out, CORE::CString& problem ) const;

    /**
     *  Reads a file written by Save() and replaces the content. False with a text in 'problem' for a stream that is no
     *  ".gupprobes" file, has a version this build does not know, ends early or holds counts that do not fit in it.
     */
    bool Load( CORE::CIOAccess& in, CORE::CString& problem );

    /** Writes the file at a VFS path, replacing what is there */
    bool SaveFile( const CORE::CString& vfsPath, CORE::CString& problem ) const;

    /** Reads the file at a VFS path */
    bool LoadFile( const CORE::CString& vfsPath, CORE::CString& problem );

    private:

    TBlockLocationVector m_fieldBlocks;
    TBlockLocationVector m_biasBlocks;
    bool m_isLoaded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H ? */
