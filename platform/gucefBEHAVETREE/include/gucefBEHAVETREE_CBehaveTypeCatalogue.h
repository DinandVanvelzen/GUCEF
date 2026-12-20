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

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H
#define GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H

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

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#include "gucefBEHAVETREE_CBehaveTypeDescriptor.h"
#define GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H ? */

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
 *  Descriptors of types of nodes, decorators and services of behavior trees, the contents of a file "<name>.gupbtypes.<codec>":
 *    { "format": "gupbtypes", "version": 1, "name": "guards",
 *      "types": [ { "role", "type", "class", "title", "category", "help", "keywords", "origin",
 *                   "properties": [ { "name", "type", "default", "minimum", "maximum", "unit", "choices": [], "required", "sourceType", "help" } ] } ] }
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveTypeCatalogue : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CBehaveTypeDescriptor >      TTypeVector;

    static const CString FormatName;        /**< "gupbtypes" */
    static const CString FileExtension;     /**< ".gupbtypes", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CBehaveTypeCatalogue( void );

    virtual ~CBehaveTypeCatalogue();

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    const TTypeVector& GetTypes( void ) const;

    /** Adds the descriptor, one of the same role, type and class name is replaced */
    void SetType( const CBehaveTypeDescriptor& value );

    /** The descriptor of a type, for an external type found by its class name, GUCEF_NULL when there is none */
    const CBehaveTypeDescriptor* FindType( const CString& role, const CString& typeName, const CString& className ) const;

    /** Replaces the contents with the document, when it cannot be read the contents are left as they were */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "<name>.gupbtypes.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    bool LoadFromFile( const CString& path );

    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CBehaveTypeCatalogue& other ) const;

    bool operator!=( const CBehaveTypeCatalogue& other ) const;

    private:

    CString m_name;
    TTypeVector m_types;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H ? */
