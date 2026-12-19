/*
 *  assetpluginBLEND: The node tree of a material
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The node tree of a material, with the lookups that follow its links: the node that feeds an input socket, through
 *  reroute nodes and through node groups (a group node is entered through its output, the group input node leads back
 *  out to the input of the group node). Nothing is evaluated here: the evaluator reads the nodes that are found.
 *
 *  Sockets are matched by their identifier and then by their name, as the socket sets of Blender versions differ in
 *  names but keep identifiers.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendNodeGraph
{
    public:

    typedef GUCEF::vector< CBlendStructView > TViewVector;

    /** The place a value of an input socket comes from */
    class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CSource
    {
        public:

        CSource( void );

        /** Whether a node feeds the input (else the default value of the socket applies) */
        bool IsLinked( void ) const;

        /** The node that feeds the input; invalid when the input is not linked */
        const CBlendStructView& GetNode( void ) const;

        /** The output socket of that node that feeds the input */
        const CBlendStructView& GetOutputSocket( void ) const;

        /** The input socket that was looked up; its default value is the value when the input is not linked */
        const CBlendStructView& GetInputSocket( void ) const;

        /** The group nodes that the lookup entered, the outermost first: the context of GetNode() */
        const TViewVector& GetGroups( void ) const;

        void SetNode( const CBlendStructView& node, const CBlendStructView& outputSocket );
        void SetInputSocket( const CBlendStructView& inputSocket );
        void SetGroups( const TViewVector& groups );

        private:

        CBlendStructView m_node;
        CBlendStructView m_outputSocket;
        CBlendStructView m_inputSocket;
        TViewVector m_groups;
    };

    /** The graph of a bNodeTree view; an invalid tree gives an invalid graph */
    CBlendNodeGraph( const CBlendStructView& tree );

    bool IsValid( void ) const;

    const CBlendStructView& GetTree( void ) const;

    /** The nodes of the tree, or of the tree that a group node holds */
    static void GetNodes( const CBlendStructView& tree, TViewVector& nodes );

    /** The node with the type name that is the active output (NODE_DO_OUTPUT), else the first one of that type */
    bool FindOutputNode( const CORE::CString& idName, CBlendStructView& node ) const;

    /** The first node of the tree with the type name */
    bool FindNode( const CORE::CString& idName, CBlendStructView& node ) const;

    /** The socket of a node by identifier, then by name */
    static bool FindSocket( const CBlendStructView& node, bool isInput, const CORE::CString& name, CBlendStructView& socket );

    /** The source of the input of a node, in the context of the group nodes (empty for the node tree itself) */
    CSource Trace( const CBlendStructView& node, const CORE::CString& inputName, const TViewVector& groups ) const;

    /** The source of an input socket */
    CSource TraceSocket( const CBlendStructView& inputSocket, const TViewVector& groups ) const;

    /** The default value of a socket: up to four numbers; the number of values, 0 for a socket without a number */
    static UInt32 ReadSocketValue( const CBlendStructView& socket, Float32 values[ 4 ] );

    /** The text of a string socket or of a node name, for reports: the type name of the node */
    static CORE::CString GetNodeTypeName( const CBlendStructView& node );

    private:

    CBlendNodeGraph( const CBlendNodeGraph& src );                /**< not implemented */
    CBlendNodeGraph& operator=( const CBlendNodeGraph& src );     /**< not implemented */

    CSource TraceInput( const CBlendStructView& inputSocket, const TViewVector& groups, UInt32 depth ) const;

    private:

    CBlendStructView m_tree;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H ? */
