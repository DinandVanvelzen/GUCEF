/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#ifndef GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#define GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_WEB_MACROS_H
#include "gucefWEB_macros.h"
#define GUCEF_WEB_MACROS_H
#endif /* GUCEF_WEB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The body of a multipart/form-data request (RFC 7578): text fields and files, as HTTP APIs that take an upload want
 *  them. The files are kept in memory.
 */
class GUCEF_WEB_PUBLIC_CPP CHttpMultipartFormData
{
    public:

    /** Makes a form with a random boundary */
    CHttpMultipartFormData( void );

    ~CHttpMultipartFormData();

    /** Characters that would break out of a header line (CR, LF, double quote) are left out of names */
    void AddField( const CORE::CString& name, const CORE::CString& value );

    void AddFile( const CORE::CString& name            ,
                  const CORE::CString& fileName        ,
                  const CORE::CString& mimeType        ,
                  const CORE::CDynamicBuffer& content  );

    /** The value of the Content-Type header of the request, with the boundary */
    CORE::CString GetContentType( void ) const;

    const CORE::CString& GetBoundary( void ) const;

    /** The whole body, closing boundary included; the form is not changed */
    void Build( CORE::CDynamicBuffer& body ) const;

    private:

    CHttpMultipartFormData( const CHttpMultipartFormData& src );              /**< not implemented */
    CHttpMultipartFormData& operator=( const CHttpMultipartFormData& src );   /**< not implemented */

    CORE::CString m_boundary;
    CORE::CDynamicBuffer m_parts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H ? */
