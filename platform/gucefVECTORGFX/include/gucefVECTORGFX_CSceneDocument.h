/*
 *  gucefVECTORGFX: a document of elements that changes by operations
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

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CISceneDocumentListener;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< UInt64, CSceneElement > TSceneElementMap;
typedef GUCEF::vector< CISceneDocumentListener* > TSceneDocumentListenerVector;

/** When a value was set: the clock and the client of the operation, compared in this order */
typedef std::pair< UInt64, UInt32 > TSceneStamp;
typedef GUCEF::map< UInt64, TSceneStamp > TSceneStampMap;
typedef GUCEF::map< CORE::CString, TSceneStamp > TScenePropertyStampMap;
typedef GUCEF::map< UInt64, TScenePropertyStampMap > TSceneElementStampMap;
typedef GUCEF::map< UInt64, GUCEF::set< UInt64 > > TSceneIdSetMap;
typedef GUCEF::map< CORE::CString, GUCEF::set< UInt64 > > TSceneKeyMap;

/**
 *  A document of elements in a tree. Every change is an operation given to Apply(); there is no other way to change an
 *  element. Elements of types that nobody registered are kept. The document is used from one thread.
 *
 *  Several authors: every value keeps the clock and the client of the operation that set it, and the higher one stays;
 *  an element is there when it was created later than it was deleted, as are its parents. The result does not depend on
 *  the order in which operations of other authors arrive. Parents that authors turned into a circle at the same time are
 *  cut at the element with the lowest id, which then stands at the top.
 *
 *  View state (selection, viewport, folding, live state) is not part of it.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneDocument
{
    public:

    CSceneDocument( void );

    ~CSceneDocument();

    /** The author of the elements and operations made here, 1 to 2^20-1 */
    void SetClientId( UInt32 clientId );

    UInt32 GetClientId( void ) const;

    UInt64 MakeElementId( void );

    /** Rises with every change */
    UInt64 GetRevision( void ) const;

    /**
     *  A local change: author and clock are filled in. All or nothing: a batch with an operation that cannot be applied
     *  changes nothing. 'applied' has the previous values, which MakeInverse() needs
     */
    bool Apply( const CSceneOperation& operation, CSceneOperation& applied, CORE::CString& reason, bool isUndo = false );

    /** A change of another author, which keeps its author and clock and is merged */
    bool ApplyRemote( const CSceneOperation& operation, CSceneOperation& applied, CORE::CString& reason );

    static bool MakeInverse( const CSceneOperation& applied, CSceneOperation& inverse );

    const CSceneElement* FindElement( UInt64 id ) const;

    const CSceneElement* FindElementByKey( const CORE::CString& applicationKey ) const;

    /** In their order; 0 for the top */
    void GetChildren( UInt64 parentId, GUCEF::vector< UInt64 >& ids ) const;

    /** Every element, a parent before its children and siblings in their order, one named layer after the other: from the back to the front */
    const GUCEF::vector< UInt64 >& GetDrawingOrder( void ) const;

    /** The elements that name the element as their source, target or tie */
    const GUCEF::set< UInt64 >& GetReferrers( UInt64 id ) const;

    /** Whether the element is below the other one */
    bool IsDescendant( UInt64 id, UInt64 ancestorId ) const;

    /** All below the element, a parent before its children */
    void GetDescendants( UInt64 id, GUCEF::vector< UInt64 >& ids ) const;

    /** The key behind all children of the parent */
    CORE::CString MakeOrderAtEnd( UInt64 parentId ) const;

    /** In the order of the ids */
    void GetElementIds( GUCEF::vector< UInt64 >& ids ) const;

    UInt32 GetElementCount( void ) const;

    bool GetAbsolutePosition( UInt64 id, Float64& x, Float64& y ) const;

    void Clear( void );

    /**
     *  Replaces all elements by those of a file. 'fileMembers' is what the file has beside them; it is written again.
     *  False, with nothing changed, for an id that is there twice. A parent that is missing or closes a circle is dropped
     */
    bool Reset( const TSceneElementVector& elements, const CORE::CDataNode& fileMembers, CORE::CString& reason );

    const CORE::CDataNode& GetFileMembers( void ) const;

    /** Takes over everything but the listeners, which are not told */
    void CopyFrom( const CSceneDocument& src );

    /** The same elements with the same values */
    bool IsEqual( const CSceneDocument& other ) const;

    /** Not owned */
    void AddListener( CISceneDocumentListener* listener );

    void RemoveListener( CISceneDocumentListener* listener );

    private:

    CSceneDocument( const CSceneDocument& src );              /**< not implemented */
    CSceneDocument& operator=( const CSceneDocument& src );   /**< not implemented */

    void Stamp( CSceneOperation& operation );
    bool Validate( const CSceneOperation& operation, GUCEF::map< UInt64, UInt64 >& parents, GUCEF::set< UInt64 >& deleted, CORE::CString& reason ) const;
    bool WouldExist( UInt64 id, const GUCEF::map< UInt64, UInt64 >& parents, const GUCEF::set< UInt64 >& deleted ) const;
    bool Execute( CSceneOperation& operation, bool isRemote );
    void NotifyApplied( const CSceneOperation& operation, bool isUndo );
    void NotifyReset( void );
    void ClearElements( void );

    CSceneElement* FindRecord( UInt64 id );
    bool MergeSet( UInt64 id, const CORE::CString& name, const CSceneValue& value, const TSceneStamp& stamp );
    bool MergeCreate( const CSceneElement& element, const TSceneStamp& stamp );
    bool IsAlive( UInt64 id ) const;
    void Show( UInt64 id );
    void Hide( UInt64 id );
    void RebuildVisible( void );
    void IndexProperty( UInt64 id, const CORE::CString& name, const CSceneValue& value, bool add );
    void IndexElement( const CSceneElement& element, bool add );

    TSceneElementMap m_elements;             /**< what the document shows */
    TSceneElementMap m_hidden;               /**< elements that are deleted, below a deleted one, or known from their values only */
    TSceneStampMap m_created;
    TSceneStampMap m_deleted;
    TSceneElementStampMap m_stamps;
    GUCEF::map< UInt64, CSceneValue > m_cutParents;   /**< the parents that would close a circle */
    TSceneIdSetMap m_children;
    TSceneIdSetMap m_referrers;
    TSceneKeyMap m_keys;
    CORE::CDataNode m_fileMembers;
    mutable GUCEF::vector< UInt64 > m_drawingOrder;
    mutable bool m_drawingOrderValid;
    bool m_needsRebuild;
    TSceneDocumentListenerVector m_listeners;
    UInt32 m_clientId;
    UInt64 m_nextCounter;
    UInt64 m_clock;
    UInt64 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */
