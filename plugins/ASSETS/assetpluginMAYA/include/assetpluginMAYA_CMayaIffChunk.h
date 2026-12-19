/*
 *  assetpluginMAYA: CMayaIffChunk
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H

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
 *  One chunk of an IFF file: its tag, where its data is, and for a form the type of the form. The chunks of a form follow
 *  the form in the list of the file, with the index of the form as parent.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaIffChunk
{
    public:

    CMayaIffChunk( void );

    /** 'tag' and 'formType' are the four characters as a number, the first character in the highest byte */
    CMayaIffChunk( UInt32 tag, UInt32 formType, bool isForm, Int32 parent, UInt64 dataOffset, UInt64 dataSize );

    ~CMayaIffChunk();

    CORE::CString GetTag( void ) const;

    UInt32 GetTagCode( void ) const;

    /** The type of a form ("Maya", "HEAD"); empty for a chunk that is no form */
    CORE::CString GetFormType( void ) const;

    UInt32 GetFormTypeCode( void ) const;

    /** The code of four characters */
    static UInt32 MakeCode( const char* text );

    static CORE::CString CodeToString( UInt32 code );

    bool IsForm( void ) const;

    /** The index of the form that holds the chunk, -1 at the top */
    Int32 GetParent( void ) const;

    /** The offset in the file of the data of the chunk; for a form the data after the type of the form */
    UInt64 GetDataOffset( void ) const;

    UInt64 GetDataSize( void ) const;

    private:

    UInt32 m_tag;
    UInt32 m_formType;
    bool m_isForm;
    Int32 m_parent;
    UInt64 m_dataOffset;
    UInt64 m_dataSize;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H ? */
