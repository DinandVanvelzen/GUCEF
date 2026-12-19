/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTNODES_H
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTNODES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H
#include "TestBlendWriter.h"
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The kind of default value that a socket of a test node tree has */
enum ETestSocketKind
{
    TESTSOCKET_NONE = 0,    /**< no default value */
    TESTSOCKET_FLOAT,
    TESTSOCKET_COLOR,
    TESTSOCKET_VECTOR,
    TESTSOCKET_INT
};

/**
 *  A node tree that the test states node by node: nodes with sockets that have default values, the links between the
 *  sockets, the storage struct and the ID that a node points at. Write() adds the blocks to the file of the builder.
 */
class CTestNodeTree
{
    public:

    CTestNodeTree( CTestBlendBuilder& builder );

    /** Adds a node and gives its number; the flag is bNode.flag (64 is the active output), custom1 is bNode.custom1 */
    GUCEF::UInt32 AddNode( const GUCEF::CORE::CString& idName, GUCEF::Int64 flag = 0, GUCEF::Int64 custom1 = 0 );

    /** The ID (an image or a node group) and the storage struct that the node points at */
    void SetId( GUCEF::UInt32 node, GUCEF::UInt64 address );
    void SetStorage( GUCEF::UInt32 node, const CTestStruct& storage );

    /** An input socket; the identifier is also its name unless a name is given */
    void AddInput( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier );
    void AddInputFloat( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 value );
    void AddInputColor( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 r, GUCEF::Float32 g, GUCEF::Float32 b, GUCEF::Float32 a = 1.0f );
    void AddInputVector( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 x, GUCEF::Float32 y, GUCEF::Float32 z );
    void AddInputInt( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Int32 value );

    /** An input socket that has another name than its identifier */
    void AddNamedInputFloat( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, const GUCEF::CORE::CString& name, GUCEF::Float32 value );

    /** Changes the default value of an input socket that has one */
    void SetInputValue( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 a, GUCEF::Float32 b = 0.0f, GUCEF::Float32 c = 0.0f, GUCEF::Float32 d = 1.0f );

    /** An output socket; the nodes that hold a value (Value, RGB) keep it in the default value of the output */
    void AddOutput( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier );
    void AddOutputFloat( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 value );
    void AddOutputColor( GUCEF::UInt32 node, const GUCEF::CORE::CString& identifier, GUCEF::Float32 r, GUCEF::Float32 g, GUCEF::Float32 b, GUCEF::Float32 a = 1.0f );

    /** A link from an output socket of a node to an input socket of another, by identifier */
    void Link( GUCEF::UInt32 fromNode, const GUCEF::CORE::CString& outputIdentifier, GUCEF::UInt32 toNode, const GUCEF::CORE::CString& inputIdentifier );

    /** The tree as blocks; the address of the tree. A tree with a name is an ID of its own (a node group), one without is embedded in its material */
    GUCEF::UInt64 Write( const GUCEF::CORE::CString& name = GUCEF::CORE::CString::Empty );

    /** A Principled BSDF of the layered model (4.0 and later) or of the model before, with the sockets that the importer reads and their defaults */
    GUCEF::UInt32 AddPrincipled( bool isVersion2 );

    /** The Material Output node with the surface input, as the active output */
    GUCEF::UInt32 AddMaterialOutput( void );

    /** An Image Texture node with the image; the storage has the extension, the interpolation and the projection */
    GUCEF::UInt32 AddImageTexture( GUCEF::UInt64 image, GUCEF::Int32 extension = 0, GUCEF::Int32 interpolation = 0, GUCEF::Int32 projection = 0 );

    private:

    class CSocket
    {
        public:

        CSocket( void );

        GUCEF::CORE::CString identifier;
        GUCEF::CORE::CString name;
        ETestSocketKind kind;
        GUCEF::Float32 values[ 4 ];
        GUCEF::UInt64 address;
    };

    class CNode
    {
        public:

        CNode( void );

        GUCEF::CORE::CString idName;
        GUCEF::Int64 flag;
        GUCEF::Int64 custom1;
        GUCEF::UInt64 id;
        GUCEF::CORE::CString storageName;
        GUCEF::vector< GUCEF::UInt8 > storageBytes;
        GUCEF::vector< CSocket > inputs;
        GUCEF::vector< CSocket > outputs;
        GUCEF::UInt64 address;
    };

    class CLinkInfo
    {
        public:

        GUCEF::UInt32 fromNode;
        GUCEF::UInt32 fromSocket;
        GUCEF::UInt32 toNode;
        GUCEF::UInt32 toSocket;
    };

    private:

    CTestNodeTree( const CTestNodeTree& src );
    CTestNodeTree& operator=( const CTestNodeTree& src );

    void AddSocket( GUCEF::vector< CSocket >& sockets, const GUCEF::CORE::CString& identifier, const GUCEF::CORE::CString& name, ETestSocketKind kind, GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 c, GUCEF::Float32 d );
    GUCEF::UInt32 FindSocket( const GUCEF::vector< CSocket >& sockets, const GUCEF::CORE::CString& identifier ) const;
    GUCEF::UInt64 WriteSockets( const GUCEF::vector< CSocket >& sockets, GUCEF::UInt64& last );

    private:

    CTestBlendBuilder& m_builder;
    GUCEF::vector< CNode > m_nodes;
    GUCEF::vector< CLinkInfo > m_links;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTNODES_H ? */
