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

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryOptionDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H ? */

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
 *  An environment query: the options that are tried in order until one gives an item, the parameters that its numbers
 *  can take from the one that runs the query, and which of the items are returned. The contents of an environment query file.
 *
 *  An environment query file is named "<name>.gupeqs.<codec>", for example "findCover.gupeqs.json". The last
 *  extension names the data store codec of the CORE codec registry that reads and writes the file ("json", "dnc" for the
 *  binary data node form, "xml", ...). The contents are a data tree, shown here in its JSON form:
 *    { "format": "gupeqs", "version": 1, "name": "findCover", "runMode": "singleBestItem",
 *      "parameters": { "Radius": 500 },
 *      "options": [ { "generator": { "type", ... }, "tests": [ { "type", "purpose", ... } ] } ] }
 *  Members that equal their default are left out. Members this version does not know are ignored.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryDefinition : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CEnvQueryOptionDefinition >      TOptionVector;
    typedef CEnvQueryFloatValue::TParameterMap              TParameterMap;

    static const CString FormatName;        /**< "gupeqs" */
    static const CString FileExtension;     /**< ".gupeqs", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CEnvQueryDefinition( void );

    explicit CEnvQueryDefinition( const CString& name );

    virtual ~CEnvQueryDefinition();

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    TEnvQueryRunMode GetRunMode( void ) const;

    void SetRunMode( const TEnvQueryRunMode runMode );

    void AddOption( const CEnvQueryOptionDefinition& option );

    const TOptionVector& GetOptions( void ) const;

    /** Gives the query parameter the default value that a query that does not set it uses */
    void SetParameter( const CString& name, const Float32 value );

    const TParameterMap& GetParameters( void ) const;

    /** Checks that the query has options and that the numbers of the generators and tests can be used */
    bool Validate( CString& problem ) const;

    /**
     *  Replaces the contents with the tree, when the tree cannot be read the contents are left as they were.
     *  The tree is the document itself or has the document as its only child.
     */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The file name of a query named so in the given codec, "<name>.gupeqs.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    /** Reads a query file from disk with the codec selected by the last extension of the file name */
    bool LoadFromFile( const CString& path );

    /** Writes a query file to disk with the codec selected by the last extension of the file name */
    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CEnvQueryDefinition& other ) const;

    bool operator!=( const CEnvQueryDefinition& other ) const;

    private:

    CString m_name;
    TEnvQueryRunMode m_runMode;
    TOptionVector m_options;
    TParameterMap m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */
