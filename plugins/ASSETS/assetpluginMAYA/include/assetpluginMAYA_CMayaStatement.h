/*
 *  assetpluginMAYA: CMayaStatement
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One command of a Maya ASCII file: its tokens, each with the fact whether it was written between quotes. A token that
 *  starts with a minus sign and a letter and was not quoted is a flag.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaStatement
{
    public:

    CMayaStatement( void );

    ~CMayaStatement();

    void Clear( void );

    void Add( const CORE::CString& text, bool quoted );

    UInt32 GetCount( void ) const;

    const CORE::CString& GetText( UInt32 index ) const;

    bool IsQuoted( UInt32 index ) const;

    bool IsFlag( UInt32 index ) const;

    /** The index of the flag of the name (without its minus, or the second name), after the first token; -1 for none */
    Int32 FindFlag( const char* name, const char* alternative = GUCEF_NULL ) const;

    private:

    GUCEF::vector< CORE::CString > m_texts;
    GUCEF::vector< bool > m_quoted;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */
