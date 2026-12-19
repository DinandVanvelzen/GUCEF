/*
 *  assetpluginBLEND: One block of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The index entry of a block of a Blender file: its code, the address it had in memory when the file was written, the
 *  length and the SDNA struct of its data, the number of structs it holds and where its data starts in the file bytes.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendBlock
{
    public:

    CBlendBlock( void );

    CBlendBlock( const char* code, UInt64 oldAddress, UInt64 length, UInt32 sdnaIndex, UInt64 count, UInt64 dataOffset );

    /** The code padded with NUL to four characters: "OB" for an object, "DATA", "DNA1", "ENDB" */
    const char* GetCode( void ) const;

    /** Whether the code starts with the characters of the text and has only NUL after them */
    bool HasCode( const char* code ) const;

    /** A block of an ID (object, mesh, material ...): a code of two letters */
    bool IsIdBlock( void ) const;

    UInt64 GetOldAddress( void ) const;
    UInt64 GetLength( void ) const;
    UInt32 GetSdnaIndex( void ) const;
    UInt64 GetCount( void ) const;
    UInt64 GetDataOffset( void ) const;

    private:

    char m_code[ 4 ];
    UInt64 m_oldAddress;
    UInt64 m_length;
    UInt32 m_sdnaIndex;
    UInt64 m_count;
    UInt64 m_dataOffset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H ? */
