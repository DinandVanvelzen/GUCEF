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

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H
#define GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  A property of a node of another engine, see CBehaveSourceNode: a plain value, the name of a blackboard key that gives
 *  the value, or composed data. A property that names a key can have a value as well, which is used without the key.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveSourceField
{
    public:

    CBehaveSourceField( void );

    CBehaveSourceField( const CString& name, const CString& sourceType, const CORE::CVariant& value );

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    /** The type in the source */
    const CString& GetSourceType( void ) const;

    void SetSourceType( const CString& sourceType );

    /** Null when the property has composed data or only a key */
    const CORE::CVariant& GetValue( void ) const;

    /** Whether there is a value, an empty text is one */
    bool HasValue( void ) const;

    void SetValue( const CORE::CVariant& value );

    /** The name of the blackboard key that gives the value, empty for none */
    const CString& GetKeyName( void ) const;

    void SetKeyName( const CString& keyName );

    bool HasData( void ) const;

    const CORE::CDataNode& GetData( void ) const;

    /** Sets composed data, the node gets the name of the property */
    void SetData( const CORE::CDataNode& data );

    private:

    CString m_name;
    CString m_sourceType;
    CORE::CVariant m_value;
    CString m_keyName;
    bool m_hasData;
    CORE::CDataNode m_data;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H ? */
