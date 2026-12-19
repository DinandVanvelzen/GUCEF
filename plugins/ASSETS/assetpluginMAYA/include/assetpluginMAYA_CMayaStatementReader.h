/*
 *  assetpluginMAYA: CMayaStatementReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#include "assetpluginMAYA_CMayaStatement.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */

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
 *  Cuts the text of a Maya ASCII file into statements: tokens separated by white space, strings between quotes with the
 *  escapes of the quote, the backslash, the new line, the tab and the carriage return, comments after two slashes and between
 *  slash-star and star-slash, and a semicolon that ends a statement.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaStatementReader
{
    public:

    CMayaStatementReader( const char* text, UInt64 size );

    ~CMayaStatementReader();

    /** The next statement; false at the end of the text */
    bool Next( CMayaStatement& statement );

    /** Whether the statement that Next() returned last ended with its semicolon; a file that is cut off ends in one that did not */
    bool IsTerminated( void ) const;

    /** The first comment of the file, which holds the version of Maya; empty when the file starts with a command */
    const CORE::CString& GetFirstComment( void ) const;

    private:

    CMayaStatementReader( const CMayaStatementReader& src );
    CMayaStatementReader& operator=( const CMayaStatementReader& src );

    const char* m_text;
    UInt64 m_size;
    UInt64 m_position;
    bool m_sawStatement;
    bool m_terminated;
    CORE::CString m_firstComment;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H ? */
