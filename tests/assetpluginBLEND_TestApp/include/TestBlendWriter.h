/*
 *  assetpluginBLEND_TestApp: Test application for the BLEND plugin of the asset converter (assetpluginBLEND)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bytes of a Blender file are written here the way the format description has them: a header, blocks with a block
 *  header, a DNA1 block with the SDNA, an ENDB block. The SDNA is made from the text of the structs ("int totvert;
 *  float loc[3]; Object *parent; ListBase modifiers;"), so every generation of Blender is another SDNA text and not
 *  another writer. Offsets are the sum of the sizes of the fields before, as the format has it.
 */
class CTestSdna
{
    public:

    CTestSdna( GUCEF::UInt32 pointerSize );

    /** Adds a struct; the structs it embeds have to be added before it, pointers may name structs that follow */
    void AddStruct( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& fields );

    GUCEF::Int32 FindStruct( const GUCEF::CORE::CString& name ) const;
    GUCEF::UInt32 GetStructSize( const GUCEF::CORE::CString& name ) const;

    /** The place of a field (the path may go through embedded structs with dots) */
    bool FindField( const GUCEF::CORE::CString& structName, const GUCEF::CORE::CString& path, GUCEF::UInt32& offset, GUCEF::UInt32& elementSize, GUCEF::UInt32& elementCount, GUCEF::CORE::CString& typeName ) const;

    /** The "SDNA" record, the data of the DNA1 block */
    void Serialize( GUCEF::CORE::CDynamicBuffer& out, bool isLittleEndian ) const;

    GUCEF::UInt32 GetPointerSize( void ) const;

    private:

    GUCEF::Int32 TypeIndex( const GUCEF::CORE::CString& name );

    private:

    GUCEF::UInt32 m_pointerSize;
    GUCEF::CORE::CString::StringVector m_types;
    GUCEF::vector< GUCEF::UInt32 > m_typeSizes;
    GUCEF::CORE::CString::StringVector m_names;
    GUCEF::vector< GUCEF::Int32 > m_structTypes;                                        // per struct: its type
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > m_fieldTypes;                       // per struct: the type of every field
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > m_fieldNames;                       // per struct: the name of every field
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > m_fieldOffsets;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > m_fieldElementSizes;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > m_fieldElementCounts;
    GUCEF::vector< GUCEF::CORE::CString::StringVector > m_fieldPlainNames;
};

/*-------------------------------------------------------------------------*/

/** The bytes of one struct of a SDNA, set by field name */
class CTestStruct
{
    public:

    CTestStruct( const CTestSdna& sdna, const GUCEF::CORE::CString& structName, bool isLittleEndian );

    CTestStruct& Int( const GUCEF::CORE::CString& path, GUCEF::Int64 value, GUCEF::UInt32 index = 0 );
    CTestStruct& Float( const GUCEF::CORE::CString& path, GUCEF::Float64 value, GUCEF::UInt32 index = 0 );
    CTestStruct& Floats( const GUCEF::CORE::CString& path, const GUCEF::Float32* values, GUCEF::UInt32 count );
    CTestStruct& Text( const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& text );
    CTestStruct& Pointer( const GUCEF::CORE::CString& path, GUCEF::UInt64 address, GUCEF::UInt32 index = 0 );

    const GUCEF::CORE::CString& GetStructName( void ) const;
    const GUCEF::vector< GUCEF::UInt8 >& GetBytes( void ) const;

    private:

    void Put( GUCEF::UInt32 at, GUCEF::UInt64 value, GUCEF::UInt32 byteCount );

    private:

    const CTestSdna& m_sdna;
    GUCEF::CORE::CString m_structName;
    bool m_isLittleEndian;
    GUCEF::vector< GUCEF::UInt8 > m_bytes;
};

/*-------------------------------------------------------------------------*/

/** Bytes of data that a block holds that is not a struct: numbers in the byte order of the file */
class CTestBytes
{
    public:

    CTestBytes( bool isLittleEndian );

    CTestBytes& Byte( GUCEF::UInt32 value );
    CTestBytes& Short( GUCEF::Int32 value );
    CTestBytes& Long( GUCEF::Int64 value );
    CTestBytes& Float( GUCEF::Float32 value );
    CTestBytes& Pointer( GUCEF::UInt64 value, GUCEF::UInt32 pointerSize );
    CTestBytes& Raw( const GUCEF::UInt8* bytes, GUCEF::UInt32 count );

    const GUCEF::vector< GUCEF::UInt8 >& GetBytes( void ) const;

    private:

    void Put( GUCEF::UInt64 value, GUCEF::UInt32 byteCount );

    private:

    bool m_isLittleEndian;
    GUCEF::vector< GUCEF::UInt8 > m_bytes;
};

/*-------------------------------------------------------------------------*/

/** The blocks of a file under construction, and the file that they make */
class CTestBlendFile
{
    public:

    /** 'version' is the number of the header: 402 for 4.2, 500 for 5.0 */
    CTestBlendFile( GUCEF::UInt32 pointerSize, bool isLittleEndian, bool isLargeHeader, GUCEF::UInt32 version );

    CTestSdna& GetSdna( void );
    const CTestSdna& GetSdna( void ) const;
    bool IsLittleEndian( void ) const;

    /** A fresh old address; the next one is a gap further, so a pointer into a block is not a pointer to the next */
    GUCEF::UInt64 NewAddress( void );

    /** A block of structs (or of raw data when the struct name is empty); the address is new unless given */
    GUCEF::UInt64 AddBlock( const char* code, const GUCEF::CORE::CString& structName, GUCEF::UInt64 count, const GUCEF::vector< GUCEF::UInt8 >& bytes, GUCEF::UInt64 address = 0 );
    GUCEF::UInt64 AddStruct( const char* code, const CTestStruct& item, GUCEF::UInt64 address = 0 );
    GUCEF::UInt64 AddRaw( const CTestBytes& bytes );

    /** The structs as one block, the way an array of structs is written */
    GUCEF::UInt64 AddStructs( const char* code, const GUCEF::vector< CTestStruct >& items );

    /** The file; the blocks in the order they were added, then DNA1 and ENDB */
    void Serialize( GUCEF::CORE::CDynamicBuffer& out ) const;

    /** A block that is added after the SDNA description is complete (the blocks are only described by it) */
    GUCEF::UInt32 GetBlockCount( void ) const;

    private:

    GUCEF::UInt32 m_version;
    bool m_isLittleEndian;
    bool m_isLargeHeader;
    CTestSdna m_sdna;
    GUCEF::UInt64 m_nextAddress;
    GUCEF::CORE::CString::StringVector m_codes;
    GUCEF::CORE::CString::StringVector m_structNames;
    GUCEF::vector< GUCEF::UInt64 > m_addresses;
    GUCEF::vector< GUCEF::UInt64 > m_counts;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt8 > > m_data;
};

/*-------------------------------------------------------------------------*/

/** The geometry of a mesh as the test states it: Blender's V up for the UVs, faces as lists of vertices */
class CTestMeshData
{
    public:

    CTestMeshData( void );

    /** A unit cube centred on the origin, six quads, slot 0, all faces flat */
    static CTestMeshData Cube( void );

    /** The vertex and the corners of one face */
    void AddFace( GUCEF::UInt32 a, GUCEF::UInt32 b, GUCEF::UInt32 c, GUCEF::UInt32 d = 0xFFFFFFFFu, GUCEF::Int32 slot = 0 );
    void AddVertex( GUCEF::Float32 x, GUCEF::Float32 y, GUCEF::Float32 z );

    GUCEF::UInt32 GetCornerCount( void ) const;

    GUCEF::vector< GUCEF::Float32 > positions;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt32 > > faces;
    GUCEF::vector< GUCEF::Int32 > slots;
    GUCEF::vector< GUCEF::UInt8 > smooth;                           // one flag per face, 1 is smooth
    GUCEF::vector< GUCEF::Float32 > uvs;                            // two per corner, empty for no UV map
    GUCEF::vector< GUCEF::Float32 > uvs2;                           // a second map
    GUCEF::vector< GUCEF::vector< GUCEF::Float32 > > moreUvs;       // more maps (files of the attribute layout)
    GUCEF::vector< GUCEF::UInt32 > sharpEdges;                      // pairs of vertices
    GUCEF::vector< GUCEF::Int16 > customNormals;                    // two numbers per corner
    GUCEF::vector< GUCEF::UInt8 > byteColours;                      // four bytes per corner, sRGB, empty for none
    GUCEF::UInt32 slotCount;
    bool hasAutoSmooth;
    GUCEF::Float32 smoothAngle;
    bool hasVertexGroups;
    GUCEF::vector< GUCEF::CORE::CString > groupNames;               // the vertex groups of the mesh
    GUCEF::vector< GUCEF::vector< GUCEF::Float32 > > vertexWeights; // per vertex the weight in every group, 0 for none
    GUCEF::UInt64 key;                                              // the address of the Key block of the shape keys, 0 for none
};

/*-------------------------------------------------------------------------*/

enum ETestMeshLayout
{
    MESHLAYOUT_ATTRIBUTE = 0,       /**< Blender 3.6 and later: attributes in custom data layers */
    MESHLAYOUT_POLYGON,             /**< Blender 2.63 to 3.5: MVert, MEdge, MPoly, MLoop, MLoopUV */
    MESHLAYOUT_TESSFACE             /**< up to Blender 2.62: MFace with MTFace */
};

/** The options of a file: the header, the layout of meshes and the length of the names of IDs */
class CTestBlendOptions
{
    public:

    CTestBlendOptions( void );

    GUCEF::UInt32 pointerSize;
    bool isLittleEndian;
    bool isLargeHeader;
    GUCEF::UInt32 version;
    ETestMeshLayout layout;
    GUCEF::UInt32 idNameLength;
    bool hasLegacyScene;            /**< a Scene of Blender before 2.80: the objects are in the list of Base links, with the layers mask, and a background set */
};

/** Writes the objects of a scene (meshes, materials, images, collections) as blocks of a file */
class CTestBlendBuilder
{
    public:

    CTestBlendBuilder( const CTestBlendOptions& options );

    CTestBlendFile& File( void );
    const CTestBlendOptions& GetOptions( void ) const;

    /** An ID struct with the code and name set, and the list of items written as separate blocks with the links between them */
    CTestStruct IdStruct( const GUCEF::CORE::CString& structName, const char* code, const GUCEF::CORE::CString& name );
    GUCEF::UInt64 AddList( const char* code, GUCEF::vector< CTestStruct >& items, GUCEF::UInt64& last );

    GUCEF::UInt64 AddMesh( const GUCEF::CORE::CString& name, const CTestMeshData& mesh, const GUCEF::vector< GUCEF::UInt64 >& materials = GUCEF::vector< GUCEF::UInt64 >() );

    /** A material with a base colour; with an image, a node tree where the image feeds the base colour */
    GUCEF::UInt64 AddMaterial( const GUCEF::CORE::CString& name, GUCEF::Float32 r, GUCEF::Float32 g, GUCEF::Float32 b, GUCEF::UInt64 image = 0, bool useNodes = false );

    /** An image that has its pixels packed (bytes not NULL) or a file path */
    GUCEF::UInt64 AddImage( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& filePath, const GUCEF::vector< GUCEF::UInt8 >* packedBytes, GUCEF::Int32 alphaMode = 0, const GUCEF::CORE::CString& colourSpace = GUCEF::CORE::CString::Empty );

    /** A material of a node tree (see CTestNodeTree) with its blend settings; the colour is the viewport colour */
    GUCEF::UInt64 AddNodeMaterial( const GUCEF::CORE::CString& name, GUCEF::Float32 r, GUCEF::Float32 g, GUCEF::Float32 b, GUCEF::UInt64 tree, GUCEF::Int32 blendMethod = 0, GUCEF::Float32 alphaThreshold = 0.5f, GUCEF::Int32 blendFlag = 0, GUCEF::Int32 surfaceRenderMethod = 1 );

    GUCEF::UInt64 AddObject( const GUCEF::CORE::CString& name, GUCEF::Int32 type, GUCEF::UInt64 data, GUCEF::UInt64 parent );

    /** Places an object that was added: location, rotation (angles of the rotation mode, or a quaternion w x y z), scale */
    void PlaceObject( GUCEF::UInt64 object, const GUCEF::Float32* location, const GUCEF::Float32* rotation, GUCEF::Int32 rotationMode, const GUCEF::Float32* scale );

    /** Settings of an added object: its render restriction, the material slots it owns and the modifiers it has */
    void SetObjectRestriction( GUCEF::UInt64 object, GUCEF::Int32 restrictFlag );
    void SetObjectSlots( GUCEF::UInt64 object, const GUCEF::vector< GUCEF::UInt64 >& materials );
    void SetObjectModifiers( GUCEF::UInt64 object, GUCEF::UInt32 count );

    /** Adds a modifier of its own struct (SubsurfModifierData and so on, with 'modifier.type' and 'modifier.mode' set) to the stack of the object, which then holds only such modifiers */
    void AddObjectModifier( GUCEF::UInt64 object, const CTestStruct& modifier );

    /** The render resolution of the scene */
    void SetResolution( GUCEF::Int32 width, GUCEF::Int32 height );
    void SetParentInverse( GUCEF::UInt64 object, const GUCEF::Float32* columnMajor16 );

    /** The struct of an added object, for the fields that the animation and rig tests set (the pose, the animation data, the bone it hangs on) */
    CTestStruct& ObjectStruct( GUCEF::UInt64 object );

    /** Makes the object use another object as the shape of a bone of its pose */
    void SetBoneShape( GUCEF::UInt64 armature, GUCEF::UInt64 shape );

    GUCEF::UInt64 AddCollection( const GUCEF::CORE::CString& name, const GUCEF::vector< GUCEF::UInt64 >& objects, const GUCEF::vector< GUCEF::UInt64 >& children, GUCEF::Int32 flag = 0 );

    /** A collection of a view layer; the children are layer collections too */
    GUCEF::UInt64 AddLayerCollection( GUCEF::UInt64 collection, GUCEF::Int32 flag, const GUCEF::vector< GUCEF::UInt64 >& children );

    /** A linked item: a block with only the ID header that points at a library */
    GUCEF::UInt64 AddLinkedPlaceholder( const char* code, const GUCEF::CORE::CString& name, GUCEF::UInt64 library );
    GUCEF::UInt64 AddLibrary( const GUCEF::CORE::CString& path );

    /** The scene with its master collection and the view layer; the scene scale of the units */
    void AddScene( const GUCEF::CORE::CString& name, GUCEF::UInt64 masterCollection, const GUCEF::vector< GUCEF::UInt64 >& topLayerCollections, GUCEF::Float32 scaleLength );

    /** A Blender Internal material (before 2.80, no node tree): the diffuse colour, the alpha and the number of texture slots that hold a texture */
    GUCEF::UInt64 AddInternalMaterial( const GUCEF::CORE::CString& name, GUCEF::Float32 r, GUCEF::Float32 g, GUCEF::Float32 b, GUCEF::Float32 alpha, GUCEF::UInt32 textureSlots );

    /**
     *  A scene of the layout before 2.80 (options.hasLegacyScene): a Base per object with its layer mask, the layers the scene
     *  shows and the background set scene (address of a scene, 0 for none). The scene is written to the given address, or a new one.
     */
    GUCEF::UInt64 AddLegacyScene( const GUCEF::CORE::CString& name, const GUCEF::vector< GUCEF::UInt64 >& objects, const GUCEF::vector< GUCEF::UInt32 >& baseLayers, GUCEF::UInt32 sceneLayers, GUCEF::UInt64 setScene = 0, GUCEF::UInt64 address = 0 );

    /** The frame rate of the scene: frames per second and the base that divides it (30 and 1.001 are 29.97 frames per second) */
    void SetFrameRate( GUCEF::Int32 framesPerSecond, GUCEF::Float32 base );

    /** Adds the objects as blocks and gives the bytes of the file; once */
    void Write( GUCEF::CORE::CDynamicBuffer& out );

    private:

    CTestBlendBuilder( const CTestBlendBuilder& src );
    CTestBlendBuilder& operator=( const CTestBlendBuilder& src );

    void DefineStructs( void );
    void AddCustomDataLayer( GUCEF::vector< CTestStruct >& layers, GUCEF::UInt32 type, const GUCEF::CORE::CString& name, GUCEF::UInt64 data );
    void SetCustomData( CTestStruct& mesh, const GUCEF::CORE::CString& field, const GUCEF::vector< CTestStruct >& layers );

    private:

    CTestBlendOptions m_options;
    CTestBlendFile m_file;
    GUCEF::map< GUCEF::UInt64, CTestStruct > m_objects;           // objects by address, written at the end so they can be placed and changed
    GUCEF::map< GUCEF::UInt64, GUCEF::UInt64 > m_objectSlots;
    GUCEF::map< GUCEF::UInt64, GUCEF::UInt32 > m_objectModifiers;
    GUCEF::map< GUCEF::UInt64, GUCEF::vector< CTestStruct > > m_objectTypedModifiers;
    GUCEF::map< GUCEF::UInt64, GUCEF::UInt64 > m_boneShapes;
    GUCEF::map< GUCEF::UInt64, CTestStruct > m_layerCollections;
    GUCEF::map< GUCEF::UInt64, GUCEF::vector< GUCEF::UInt64 > > m_layerCollectionChildren;
    bool m_hasScene;
    GUCEF::CORE::CString m_sceneName;
    GUCEF::UInt64 m_sceneMaster;
    GUCEF::vector< GUCEF::UInt64 > m_sceneTop;
    GUCEF::Float32 m_sceneScale;
    GUCEF::Int32 m_resolutionX;
    GUCEF::Int32 m_resolutionY;
    GUCEF::Int32 m_framesPerSecond;
    GUCEF::Float32 m_frameRateBase;
};

/*-------------------------------------------------------------------------*/

/**
 *  A file with one object of the given name that has the mesh; the object is in a collection, the collection is the
 *  only layer collection of the view layer.
 */
void MakeBoxBlend( const CTestBlendOptions& options, const CTestMeshData& mesh, GUCEF::CORE::CDynamicBuffer& out, const GUCEF::CORE::CString& objectName = "Box" );

/** The bytes of a file wrapped in gzip (through the codec of the zlib plugin) */
bool WrapGzip( const GUCEF::CORE::CDynamicBuffer& plain, GUCEF::CORE::CDynamicBuffer& wrapped );

/** The bytes as a zstd stream of raw blocks (written by hand), with a skippable frame behind it as seekable files have */
void WrapZstdRaw( const GUCEF::CORE::CDynamicBuffer& plain, GUCEF::CORE::CDynamicBuffer& wrapped, GUCEF::UInt32 blockSize );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H ? */
