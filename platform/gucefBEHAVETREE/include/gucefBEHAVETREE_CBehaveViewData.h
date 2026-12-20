/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H
#define GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H
#include "gucefBEHAVETREE_CBehaveViewNode.h"
#define GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWNOTE_H
#include "gucefBEHAVETREE_CBehaveViewNote.h"
#define GUCEF_BEHAVETREE_CBEHAVEVIEWNOTE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWNOTE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H
#include "gucefBEHAVETREE_CBehaveViewParkedNode.h"
#define GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a behavior tree is shown in a diagram, the contents of a file "<name>.gupbtview.<codec>" beside the file of the tree:
 *    { "format": "gupbtview", "version": 1, "tree": "guard", "placement": "manual",
 *      "nodes": [ { "path": "0/2", "type", "name", "class", "x", "y", "folded" } ],
 *      "notes": [ { "path": "0/1", "type", "name", "class", "text" }, { "text", "x", "y", "width", "height" } ],
 *      "parked": [ { "x", "y", "node": { node of a behavior tree } } ],
 *      "view": { "x", "y", "zoom" } }
 *  Nothing in it changes what the tree does: the order of children is that of the tree. The placement "default" means that
 *  the diagram arranges the nodes itself, "manual" that the nodes have the places given here.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveViewData : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CBehaveViewNode >            TNodeVector;
    typedef GUCEF::vector< CBehaveViewNote >            TNoteVector;
    typedef GUCEF::vector< CBehaveViewParkedNode >      TParkedNodeVector;
    typedef GUCEF::map< const CBehaviorTreeNodeDefinition*, CBehaveViewNode >   TPlaceMap;
    typedef GUCEF::map< const CBehaviorTreeNodeDefinition*, CString >           TTextMap;

    static const CString FormatName;        /**< "gupbtview" */
    static const CString FileExtension;     /**< ".gupbtview", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CBehaveViewData( void );

    virtual ~CBehaveViewData();

    const CString& GetTreeName( void ) const;

    void SetTreeName( const CString& treeName );

    /** True for the placement "manual" */
    bool IsPlacedManually( void ) const;

    void SetPlacedManually( const bool isPlacedManually );

    const TNodeVector& GetNodes( void ) const;

    void AddNode( const CBehaveViewNode& node );

    const TNoteVector& GetNotes( void ) const;

    void AddNote( const CBehaveViewNote& note );

    const TParkedNodeVector& GetParkedNodes( void ) const;

    void AddParkedNode( const CBehaveViewParkedNode& parkedNode );

    Float32 GetViewX( void ) const;

    Float32 GetViewY( void ) const;

    Float32 GetZoom( void ) const;

    void SetView( const Float32 x, const Float32 y, const Float32 zoom );

    /**
     *  Adds an entry for every node below the root that has a place, and a note for every node that has a text, in the order of the
     *  tree. The path, type, name and class of the entries are filled in from the node.
     *  The placement becomes manual when there is a place.
     */
    void AddFromTree( const TBehaviorTreeNodeDefinitionNoLockPtr& root, const TPlaceMap& places, const TTextMap& texts );

    /** True when there is nothing but the name of the tree */
    bool IsEmpty( void ) const;

    /** Replaces the contents with the document, when it cannot be read the contents are left as they were */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "<name>.gupbtview.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    bool LoadFromFile( const CString& path );

    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CBehaveViewData& other ) const;

    bool operator!=( const CBehaveViewData& other ) const;

    private:

    void AddFromNode( const CBehaviorTreeNodeDefinition& node, const CString& path, const TPlaceMap& places, const TTextMap& texts );

    CString m_treeName;
    bool m_isPlacedManually;
    TNodeVector m_nodes;
    TNoteVector m_notes;
    TParkedNodeVector m_parkedNodes;
    Float32 m_viewX;
    Float32 m_viewY;
    Float32 m_zoom;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H ? */
