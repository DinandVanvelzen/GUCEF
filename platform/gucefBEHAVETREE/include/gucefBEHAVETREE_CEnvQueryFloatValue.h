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

#ifndef GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H
#define GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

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
 *  A number of an environment query that a query parameter can take the place of: the value, and the name of
 *  the query parameter whose value is used when the query has one. In documents the number is the attribute of the
 *  member name, the parameter name the attribute of the member name followed by "Param".
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryFloatValue
{
    public:

    typedef GUCEF::map< CString, Float32 >      TParameterMap;

    CEnvQueryFloatValue( void );

    explicit CEnvQueryFloatValue( const Float32 value );

    CEnvQueryFloatValue( const Float32 value, const CString& parameterName );

    Float32 GetValue( void ) const;

    void SetValue( const Float32 value );

    const CString& GetParameterName( void ) const;

    void SetParameterName( const CString& parameterName );

    /** The value of the query parameter of the name when the parameters have one, the value otherwise */
    Float32 Resolve( const TParameterMap& parameters ) const;

    /** Writes the value and the parameter name as attributes of the node when they differ from the default value and no name */
    bool Write( CORE::CDataNode& node, const char* name, const Float32 defaultValue ) const;

    void Read( const CORE::CDataNode& node, const char* name, const Float32 defaultValue );

    bool operator==( const CEnvQueryFloatValue& other ) const;

    bool operator!=( const CEnvQueryFloatValue& other ) const;

    private:

    Float32 m_value;
    CString m_parameterName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H ? */
