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

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardKeyDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H ? */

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
 *  The keys of a blackboard, the contents of a blackboard file.
 *
 *  A blackboard file is named "<name>.gupbb.<codec>", for example "wolf.gupbb.json". The last extension names the data
 *  store codec of the CORE codec registry that reads and writes the file ("json", "dnc" for the binary data node
 *  form, "xml", ...). The contents are a data tree, shown here in its JSON form:
 *    { "format": "gupbb", "version": 1, "name": "wolf", "parent": "creature",
 *      "keys": [ { "name", "type", "baseClass", "enumName", "instanceSynced", "initialValue" } ] }
 *  Members that equal their default are left out. Members this version does not know are ignored.
 *  The keys of the parent are not part of the file: MergeParent() adds them.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBlackboardDefinition : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CBlackboardKeyDefinition >   TKeyVector;

    static const CString FormatName;        /**< "gupbb" */
    static const CString FileExtension;     /**< ".gupbb", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CBlackboardDefinition( void );

    explicit CBlackboardDefinition( const CString& name );

    virtual ~CBlackboardDefinition();

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    /** The name of the blackboard that this one extends, empty for none */
    const CString& GetParentName( void ) const;

    void SetParentName( const CString& parentName );

    void Clear( void );

    /** Adds the key, a key of the same name is replaced */
    void AddKey( const CBlackboardKeyDefinition& key );

    /** @return the index of the key in GetKeys(), false when no key has the name */
    bool FindKeyIndex( const CString& name, UInt32& index ) const;

    const CBlackboardKeyDefinition* FindKey( const CString& name ) const;

    const TKeyVector& GetKeys( void ) const;

    /**
     *  Puts the keys of the parent in front of the keys of this definition. A key of this definition that has
     *  the name of a key of the parent replaces it. The parent has to be merged with its own parent first.
     */
    void MergeParent( const CBlackboardDefinition& parent );

    /** Checks that the names of the keys are not empty or used twice */
    bool Validate( CString& problem ) const;

    /**
     *  Replaces the contents with the tree, when the tree cannot be read the contents are left as they were.
     *  The tree is the document itself or has the document as its only child.
     */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The file name of a blackboard named so in the given codec, "<name>.gupbb.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    /** Reads a blackboard file from disk with the codec selected by the last extension of the file name */
    bool LoadFromFile( const CString& path );

    /** Writes a blackboard file to disk with the codec selected by the last extension of the file name */
    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CBlackboardDefinition& other ) const;

    bool operator!=( const CBlackboardDefinition& other ) const;

    private:

    CString m_name;
    CString m_parentName;
    TKeyVector m_keys;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */
