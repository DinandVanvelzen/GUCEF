/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#ifndef PROJECTGENNUGETPACKAGES_CJSONVALUE_H
#define PROJECTGENNUGETPACKAGES_CJSONVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "ProjectGenNuGetPackages_macros.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace NUGETPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A parsed JSON document: what the NuGet v3 service index, registration and flat container resources are made of.
 *  Numbers are kept as their text. Access never fails: a missing member or a member of another type gives a null value.
 */
class PROJECTGENNUGETPACKAGES_EXPORT_CPP CJsonValue
{
    public:

    enum EType
    {
        TYPE_NULL = 0 ,
        TYPE_BOOL     ,
        TYPE_NUMBER   ,
        TYPE_STRING   ,
        TYPE_ARRAY    ,
        TYPE_OBJECT
    };

    typedef GUCEF::vector< CJsonValue > TArray;
    typedef GUCEF::map< CORE::CString, CJsonValue > TObject;

    CJsonValue( void );

    /** Parses UTF-8 JSON text. False when the text is not valid JSON, or nests deeper than 64 levels */
    static bool Parse( const CORE::CString& text, CJsonValue& result );

    EType GetType( void ) const;
    bool IsNull( void ) const;

    /** The text of a string, the text of a number, "true" or "false" for a bool, empty for anything else */
    const CORE::CString& AsString( void ) const;
    bool AsBool( void ) const;

    const TArray& Items( void ) const;
    const TObject& Members( void ) const;

    /** The member of an object, a null value when it is not there. Names are compared as they are written */
    const CJsonValue& Get( const CORE::CString& name ) const;

    /** The member of an object whose name equals the given one when ignoring case, a null value when it is not there */
    const CJsonValue& GetIgnoreCase( const CORE::CString& name ) const;

    private:

    friend class CJsonParser;

    EType m_type;
    bool m_bool;
    CORE::CString m_text;
    TArray m_items;
    TObject m_members;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace NUGETPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENNUGETPACKAGES_CJSONVALUE_H ? */
