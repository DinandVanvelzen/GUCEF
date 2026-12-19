/*
 *  assetpluginMAX_TestApp: writers of synthetic 3ds Max files: chunks, objects and the compound file around them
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

#ifndef GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXWRITER_H
#define GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bytes of a chunk: little endian numbers, UTF-16 text and raw bytes, appended in order.
 */
class CTestMaxBytes
{
    public:

    CTestMaxBytes( void );

    CTestMaxBytes& U16( GUCEF::UInt16 value );

    CTestMaxBytes& U32( GUCEF::UInt32 value );

    CTestMaxBytes& I32( GUCEF::Int32 value );

    CTestMaxBytes& F32( GUCEF::Float32 value );

    CTestMaxBytes& F32s( const GUCEF::Float32* values, GUCEF::UInt32 count );

    CTestMaxBytes& Zeros( GUCEF::UInt32 count );

    CTestMaxBytes& Raw( const GUCEF::UInt8* bytes, GUCEF::UInt32 count );

    /** The text as UTF-16 units, with a terminating NUL unit when 'withNul' */
    CTestMaxBytes& Utf16( const GUCEF::CORE::CString& text, bool withNul );

    const GUCEF::CORE::CDynamicBuffer& GetBuffer( void ) const;

    private:

    GUCEF::CORE::CDynamicBuffer m_buffer;
};

/*-------------------------------------------------------------------------*/

/**
 *  A chunk of a 3ds Max stream with its children. A value type: the members are public.
 */
class CTestMaxChunk
{
    public:

    GUCEF::UInt16 id;
    bool isContainer;
    GUCEF::CORE::CDynamicBuffer data;
    GUCEF::vector< CTestMaxChunk > children;

    CTestMaxChunk( void );

    static CTestMaxChunk Leaf( GUCEF::UInt16 chunkId, const CTestMaxBytes& bytes );

    static CTestMaxChunk Container( GUCEF::UInt16 chunkId );

    /** Appends a child (this chunk becomes a container) */
    CTestMaxChunk& Add( const CTestMaxChunk& child );

    /** The first child with the identifier; GUCEF_NULL when there is none */
    CTestMaxChunk* FindChild( GUCEF::UInt16 chunkId );

    /** Writes the chunk and its children: a 6 byte header, or a 14 byte header when 'longHeader' */
    void Serialize( GUCEF::CORE::CDynamicBuffer& out, bool longHeader ) const;
};

/*-------------------------------------------------------------------------*/

/** A map channel of an Editable Poly. A value type. */
class CTestMaxChannelSpec
{
    public:

    GUCEF::Int32 channel;
    GUCEF::vector< GUCEF::Float32 > values;                         /**< 3 per map vertex */
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > faces;          /**< per polygon the map vertex of each corner */

    CTestMaxChannelSpec( void );
};

/** An Editable Poly: positions (3 per vertex), polygons with their material id, smoothing groups and diagonals, and map channels. A value type. */
class CTestMaxPolySpec
{
    public:

    GUCEF::vector< GUCEF::Float32 > positions;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > polygons;       /**< the vertices of each polygon */
    GUCEF::vector< GUCEF::UInt32 > smoothingGroups;                 /**< per polygon; missing: 0 */
    GUCEF::vector< GUCEF::UInt16 > materialIds;                     /**< per polygon; missing: 0 */
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > diagonals;      /**< per polygon the pairs of corner positions; missing: none */
    GUCEF::vector< CTestMaxChannelSpec > channels;
    bool writeUnknownWord;                                          /**< the first polygon gets the flag 0x10 and its uint32 */

    CTestMaxPolySpec( void );

    /** Adds a polygon of the vertices with the smoothing group and material id */
    void AddPolygon( const GUCEF::UInt32* vertices, GUCEF::UInt32 count, GUCEF::UInt32 smoothing, GUCEF::UInt16 materialId );

    void AddVertex( GUCEF::Float32 x, GUCEF::Float32 y, GUCEF::Float32 z );
};

/** The values of a Placement of a Bitmap. A value type. */
/** An Editable Mesh: triangles, each with the corners of a face of the file */
class CTestMaxMeshSpec
{
    public:

    GUCEF::vector< GUCEF::Float32 > positions;
    GUCEF::vector< GUCEF::UInt32 > faces;                           /**< 3 vertices per face */
    GUCEF::vector< GUCEF::UInt32 > smoothingGroups;                 /**< per face; missing: 0 */
    GUCEF::vector< GUCEF::UInt16 > materialIds;                     /**< per face; missing: 0 */
    GUCEF::vector< GUCEF::UInt32 > edgeFlags;                       /**< per face the low flag bits (edge visibility); missing: 7 */
    GUCEF::vector< CTestMaxChannelSpec > channels;                  /**< per face 3 map vertices */
    GUCEF::vector< GUCEF::Float32 > normals;                        /**< the specified normals: 3 per normal; empty: none */
    GUCEF::vector< GUCEF::UInt32 > normalFaces;                     /**< 3 normals per face */
    GUCEF::vector< bool > explicitNormals;                          /**< per normal; missing: explicit */
    bool writeLegacyTextureVertices;                                /**< the chunk of the texture vertices has data of 8 bytes instead of 4 */

    CTestMaxMeshSpec( void );

    void AddVertex( GUCEF::Float32 x, GUCEF::Float32 y, GUCEF::Float32 z );

    /** Adds a face with the smoothing groups and material id */
    void AddFace( GUCEF::UInt32 v0, GUCEF::UInt32 v1, GUCEF::UInt32 v2, GUCEF::UInt32 smoothing, GUCEF::UInt16 materialId );
};

class CTestMaxPlacementSpec
{
    public:

    GUCEF::UInt32 channel;
    GUCEF::Float32 offsetU;
    GUCEF::Float32 offsetV;
    GUCEF::Float32 tilingU;
    GUCEF::Float32 tilingV;
    GUCEF::Float32 angle;

    CTestMaxPlacementSpec( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  Builds a 3ds Max file: classes, objects with their references and the streams around them, in the layouts of the
 *  chunk descriptions of the importer. Objects are numbered in the order they are added, which is also their reference index.
 */
class CTestMaxBuilder
{
    public:

    enum EDamage
    {
        DAMAGE_NONE = 0,
        DAMAGE_SCENE_TRUNCATED = 1,         /**< the Scene stream ends inside an object */
        DAMAGE_NO_SCENE = 2,                /**< the Scene stream is missing */
        DAMAGE_NO_CLASSES = 3,              /**< the ClassDirectory3 stream is missing */
        DAMAGE_ASSETS_TRUNCATED = 4,        /**< the FileAssetMetaData3 stream ends inside a record */
        DAMAGE_NO_ASSETS = 5,               /**< the FileAssetMetaData3 stream is missing */
        DAMAGE_GZIP_CUT = 6                 /**< the gzip wrapped Scene stream is cut off inside the deflate data */
    };

    CTestMaxBuilder( void );

    /** Writes every chunk with a 14 byte header */
    void SetLongHeaders( bool longHeaders );

    /** The identifier of the chunk that holds the objects in the Scene stream (default 0x2029) */
    void SetObjectListId( GUCEF::UInt16 id );

    /** Writes the Scene and ClassDirectory3 streams gzip wrapped, through the "gzip" codec */
    void SetGzipStreams( bool gzip );

    /** Writes the asset records as a stream FileAssetMetaData2: the type and one path per record */
    void SetAssetRecordVersion2( bool version2 );

    // the objects and their references

    GUCEF::UInt32 EnsureClass( const GUCEF::CORE::CString& name, GUCEF::UInt32 superClass, GUCEF::UInt32 classIdA, GUCEF::UInt32 classIdB );

    GUCEF::Int32 AddObject( GUCEF::UInt32 classIndex );

    CTestMaxChunk& GetObject( GUCEF::Int32 object );

    /** The references as a dense list (chunk 0x2034) */
    void SetReferences( GUCEF::Int32 object, const GUCEF::vector< GUCEF::Int32 >& references );

    /** The references as the slots in use (chunk 0x2035) */
    void SetSparseReferences( GUCEF::Int32 object, GUCEF::UInt32 slotCount, const GUCEF::vector< GUCEF::Int32 >& slots, const GUCEF::vector< GUCEF::Int32 >& references );

    // nodes and controllers

    GUCEF::Int32 AddRoot( void );

    GUCEF::Int32 AddFloatController( GUCEF::Float32 value, bool withKeys );

    /** A Position/Rotation/Scale controller with Position XYZ, Euler XYZ (radians) and Bezier Scale; 'keyedPosition' gives the first position axis keys */
    GUCEF::Int32 AddTransformController( const GUCEF::Float32* position, const GUCEF::Float32* euler, const GUCEF::Float32* scale, bool keyedPosition );

    GUCEF::Int32 AddNode( const GUCEF::CORE::CString& name, GUCEF::Int32 parent, GUCEF::Int32 controller, GUCEF::Int32 geometry, GUCEF::Int32 material );

    /** Sets the object offset position of a node */
    void SetNodeOffsetPosition( GUCEF::Int32 node, const GUCEF::Float32* position );

    // geometry

    GUCEF::Int32 AddEditablePoly( const CTestMaxPolySpec& spec );
    GUCEF::Int32 AddEditableMesh( const CTestMaxMeshSpec& spec );

    /** An object of a class that is not read: Editable Mesh, camera, light, ... */
    GUCEF::Int32 AddOtherObject( const GUCEF::CORE::CString& className, GUCEF::UInt32 superClass, GUCEF::UInt32 classIdA );

    /** A derived object: the base object and a modifier of the class name on it */
    GUCEF::Int32 AddDerivedObject( GUCEF::Int32 baseObject, const GUCEF::CORE::CString& modifierName );

    // materials

    GUCEF::Int32 AddStandardMaterial( const GUCEF::CORE::CString& name, const GUCEF::Float32* diffuse, GUCEF::Float32 opacity, bool twoSided, GUCEF::Int32 diffuseBitmap );

    GUCEF::Int32 AddMultiMaterial( const GUCEF::CORE::CString& name, const GUCEF::vector< GUCEF::Int32 >& ids, const GUCEF::vector< GUCEF::Int32 >& subMaterials );

    GUCEF::Int32 AddBitmap( const GUCEF::UInt8* identifier, const CTestMaxPlacementSpec& placement );

    /** A record of the FileAssetMetaData3 stream */
    void AddAssetRecord( const GUCEF::UInt8* identifier, const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& savedPath );

    /** An identifier of 16 bytes made from the seed */
    static void MakeIdentifier( GUCEF::UInt8 seed, GUCEF::UInt8* identifier );

    // the file

    /** The compound file with the streams Scene, ClassDirectory3, FileAssetMetaData3 and a Config stream */
    bool Build( GUCEF::CORE::CDynamicBuffer& file, EDamage damage );

    bool BuildToFile( const GUCEF::CORE::CString& diskPath, EDamage damage );

    /** The bytes of the Scene and ClassDirectory3 streams */
    void BuildScene( GUCEF::CORE::CDynamicBuffer& stream ) const;

    void BuildClassDirectory( GUCEF::CORE::CDynamicBuffer& stream ) const;

    private:

    /** Wraps the bytes in gzip through the "gzip" codec; false when no such codec is loaded */
    static bool Gzip( const GUCEF::CORE::CDynamicBuffer& plain, GUCEF::CORE::CDynamicBuffer& wrapped );

    GUCEF::Int32 AddParamBlock2( GUCEF::UInt32 descriptor, GUCEF::UInt16 blockIndex, const GUCEF::vector< GUCEF::CORE::CDynamicBuffer >& parameters );

    static GUCEF::CORE::CDynamicBuffer Parameter( GUCEF::UInt16 id, GUCEF::UInt16 type, const GUCEF::Float32* values, GUCEF::UInt32 count );

    static GUCEF::CORE::CDynamicBuffer ParameterInt( GUCEF::UInt16 id, GUCEF::Int32 value );

    private:

    class CClassEntry
    {
        public:

        GUCEF::CORE::CString name;
        GUCEF::UInt32 superClass;
        GUCEF::UInt32 classIdA;
        GUCEF::UInt32 classIdB;
    };

    bool m_longHeaders;
    GUCEF::UInt16 m_objectListId;
    bool m_gzip;
    bool m_assetVersion2;
    GUCEF::vector< CClassEntry > m_classes;
    GUCEF::vector< CTestMaxChunk > m_objects;
    GUCEF::CORE::CDynamicBuffer m_assets;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXWRITER_H ? */
