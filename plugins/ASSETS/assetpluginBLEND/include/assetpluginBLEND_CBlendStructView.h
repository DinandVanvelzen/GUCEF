/*
 *  assetpluginBLEND: A struct inside a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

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
 *  A struct of a Blender file: the file, the offset of the struct in it and its SDNA struct. Fields are found by name
 *  through the SDNA of the file, so the same code reads every generation of Blender; a field the file does not have
 *  gives the fallback. A path names fields of embedded structs with dots ("id.name", "vdata.totlayer"); a pointer is
 *  followed with Deref(), a list base with GetList(). Reads outside the file or outside the block of the struct fail
 *  softly: the fallback, an invalid view, an empty list.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendStructView
{
    public:

    typedef GUCEF::vector< CBlendStructView > TViewVector;

    CBlendStructView( void );

    CBlendStructView( const CBlendFile* file, UInt64 offset, Int32 structIndex );

    /** The first struct of the data of a block, with the struct of the block */
    static CBlendStructView OfBlock( const CBlendFile& file, UInt32 blockIndex );

    /** Whether the view is of a struct of a file and lies inside it */
    bool IsValid( void ) const;

    const CBlendFile* GetFile( void ) const;
    UInt64 GetOffset( void ) const;
    Int32 GetStructIndex( void ) const;
    const CORE::CString& GetStructName( void ) const;

    /** The name of an ID struct or a struct that starts with one, without the two letter code that Blender puts in front ("OBCube" gives "Cube") */
    CORE::CString GetIdName( void ) const;

    /** The two letter code of the name of an ID ("OB", "ME", "MA", "IM", "LI") */
    CORE::CString GetIdCode( void ) const;

    /** The struct of the same type that is 'index' structs further in the same array */
    CBlendStructView Element( UInt32 index ) const;

    /** Whether the struct has the field (the path may go through embedded structs) */
    bool Has( const CORE::CString& path ) const;

    /** The field as it is described in the SDNA, NULL when the struct has no such field */
    const CBlendField* FindField( const CORE::CString& path ) const;

    Int64 GetInt( const CORE::CString& path, Int64 fallback = 0 ) const;
    Float64 GetFloat( const CORE::CString& path, Float64 fallback = 0.0 ) const;
    bool GetBool( const CORE::CString& path, bool fallback = false ) const;

    /** The characters of a char array up to the first NUL */
    CORE::CString GetString( const CORE::CString& path ) const;

    /** The elements of a numeric array field (all of its dimensions in order), as floats; the number of elements read */
    UInt32 GetFloats( const CORE::CString& path, Float32* values, UInt32 maxCount ) const;

    /** The elements of a numeric array field, as integers; the number of elements read */
    UInt32 GetInts( const CORE::CString& path, Int32* values, UInt32 maxCount ) const;

    /** The address that a pointer field holds, 0 for NULL or a field that is not there */
    UInt64 GetPointer( const CORE::CString& path ) const;

    /** The struct a pointer field points at; invalid for NULL and for a pointer that no block of the file holds */
    CBlendStructView Deref( const CORE::CString& path ) const;

    /** The struct that is embedded in the struct as a field */
    CBlendStructView Embedded( const CORE::CString& path ) const;

    /**
     *  The block data a pointer field points at: the file offset of the data and the number of bytes from there to
     *  the end of its block. For pointers to arrays of numbers.
     */
    bool GetData( const CORE::CString& path, UInt64& dataOffset, UInt64& availableBytes ) const;

    /** The structs of a list base (a "first" and "last" pointer; each struct begins with the "next" pointer) */
    bool GetList( const CORE::CString& path, TViewVector& items ) const;

    /** The structs that the pointers of a pointer array field (or the pointer array a pointer field points at) point at */
    bool GetPointerArray( const CORE::CString& path, UInt32 count, TViewVector& items ) const;

    /** The struct of an address that is the start of a block of the file */
    CBlendStructView FromAddress( UInt64 address, Int32 fallbackStruct = -1 ) const;

    private:

    bool Locate( const CORE::CString& path, const CBlendField*& field, UInt64& offset ) const;
    bool ReadNumber( const CBlendField& field, UInt64 offset, Float64& value ) const;

    private:

    const CBlendFile* m_file;
    UInt64 m_offset;
    Int32 m_structIndex;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */
