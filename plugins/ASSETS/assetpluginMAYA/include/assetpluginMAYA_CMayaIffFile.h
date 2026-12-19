/*
 *  assetpluginMAYA: CMayaIffFile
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H
#include "assetpluginMAYA_CMayaIffChunk.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFCHUNK_H ? */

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
 *  The chunk structure of a Maya binary file (.mb), an IFF file with big endian numbers. A "FOR4" form has four byte sizes and
 *  four byte alignment, a "FOR8" form (the files of Maya for 64 bit sizes) has eight byte sizes, a chunk header of 16 bytes (the
 *  tag, four bytes of padding, the size) and eight byte alignment of the data of a chunk from its start. The type of a form is four
 *  bytes in both, and the size of a form holds the type and the children, so the next element follows at the end of the form.
 *  Forms nest ("LIS4" and "LIS8" hold lists of forms the same way). The data is not copied: the memory that is parsed has to
 *  outlive the object.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaIffFile
{
    public:

    CMayaIffFile( void );

    ~CMayaIffFile();

    /** Lists the chunks; false with 'error' for memory that does not start with a form */
    bool Parse( const UInt8* data, UInt64 size, CORE::CString& error );

    UInt32 GetChunkCount( void ) const;

    const CMayaIffChunk& GetChunk( UInt32 index ) const;

    /** The data of a chunk */
    const UInt8* GetChunkData( UInt32 index ) const;

    /** The type of the first form of the file ("Maya") */
    const CORE::CString& GetFormType( void ) const;

    /** The size of the numbers of the file: 4 for FOR4, 8 for FOR8 */
    UInt32 GetWordSize( void ) const;

    /** Whether a chunk or form says it is larger than what the file holds: the chunk was cut at the end of the file */
    bool IsTruncated( void ) const;

    static UInt16 ReadUInt16( const UInt8* bytes );

    static UInt32 ReadUInt32( const UInt8* bytes );

    static UInt64 ReadUInt64( const UInt8* bytes );

    static Float32 ReadFloat32( const UInt8* bytes );

    static Float64 ReadFloat64( const UInt8* bytes );

    private:

    CMayaIffFile( const CMayaIffFile& src );
    CMayaIffFile& operator=( const CMayaIffFile& src );

    void ParseChildren( UInt64 start, UInt64 end, Int32 parent, UInt32 wordSize, UInt32 depth );

    const UInt8* m_data;
    UInt64 m_size;
    GUCEF::vector< CMayaIffChunk > m_chunks;
    CORE::CString m_formType;
    UInt32 m_wordSize;
    bool m_truncated;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAIFFFILE_H ? */
