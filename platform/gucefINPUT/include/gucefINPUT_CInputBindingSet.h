/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#define GUCEF_INPUT_CINPUTBINDINGSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H
#include "gucefINPUT_CInputMappingContext.h"
#define GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The contents of a binding file: the actions of a game and the contexts that map controls to them.
 *
 *  A binding file is named "<name>.gupinput.<codec>", for example "controls.gupinput.json". The last extension
 *  names the data store codec of the CORE codec registry that reads and writes the file ("json", "dnc" for the
 *  binary data node form, "xml", ...); the text form is ".gupinput.json". The contents are a data tree,
 *  shown here in its JSON form:
 *    { "format": "gupinput", "version": 1,
 *      "actions": [ { "name", "valueType", "consumeInput", "triggerWhenPaused", "reserveAllMappings", "accumulation",
 *                     "description", "modifiers": [ { "type", ... } ], "triggers": [ { "type", ... } ] } ],
 *      "contexts": [ { "name", "priority", "mappings": [ { "action", "control", "mappableName", "displayName",
 *                      "modifiers": [ ... ], "triggers": [ ... ] } ] } ] }
 *  Members that equal their default are left out. Members this version does not know are ignored.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputBindingSet : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CInputActionDefinition >     TActionVector;
    typedef GUCEF::vector< CInputMappingContext >       TContextVector;

    static const CString FormatName;        /**< "gupinput" */
    static const CString FileExtension;     /**< ".gupinput", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CInputBindingSet( void );

    virtual ~CInputBindingSet();

    void Clear( void );

    /** Adds the action, an action of the same name is replaced */
    void AddAction( const CInputActionDefinition& action );

    /** Adds the context, a context of the same name is replaced */
    void AddContext( const CInputMappingContext& context );

    const CInputActionDefinition* FindAction( const CString& name ) const;

    const CInputMappingContext* FindContext( const CString& name ) const;

    const TActionVector& GetActions( void ) const;

    const TContextVector& GetContexts( void ) const;

    /**
     *  Checks that names are not empty or duplicated and that every mapping names an action of the set
     *  @param problem the first problem found
     */
    bool Validate( CString& problem ) const;

    /**
     *  Replaces the contents with the tree, when the tree cannot be read the contents are left as they were.
     *  The tree is the document itself or has the document as its only child.
     */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The codec the last extension of a file name selects from the codec registry
     *  @return false when the name has no extension or no codec is registered for it
     */
    static bool GetCodecForFileName( const CString& path, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec );

    /** The file name of a binding set named so in the given codec, "<name>.gupinput.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    /** Reads a binding file from disk with the codec selected by the last extension of the file name */
    bool LoadFromFile( const CString& path );

    /** Writes a binding file to disk with the codec selected by the last extension of the file name */
    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CInputBindingSet& other ) const;

    bool operator!=( const CInputBindingSet& other ) const;

    private:

    TActionVector m_actions;
    TContextVector m_contexts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */
