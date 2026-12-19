/*
 *  assetpluginABC: CAbcCompound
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H
#include "assetpluginABC_COgawaFile.h"
#define GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H
#include "assetpluginABC_CAbcPropertyHeader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#include "assetpluginABC_CAbcTimeSampling.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAbcArchive;

/**
 *  A compound property: a list of properties, each a compound property itself, a scalar property (one value per sample) or an
 *  array property (a list of values per sample). Compounds are opened from the properties of an object or from a compound.
 *  Values are read as 64 bit floats whatever their stored type is (the 16 bit floats and integers convert exactly), and
 *  strings as text.
 *
 *  A compound reads from the file on demand and is not safe to use from several threads at once.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcCompound
{
    public:

    CAbcCompound( void );

    ~CAbcCompound();

    /** Opens the compound whose group is 'group'; false with 'error' for a group or headers that are damaged */
    bool Open( const CAbcArchive& archive, UInt64 group, CORE::CString& error );

    UInt32 GetPropertyCount( void ) const;

    const CAbcPropertyHeader& GetHeader( UInt32 index ) const;

    /** The index of the property of the name, -1 when there is none */
    Int32 Find( const CORE::CString& name ) const;

    bool Has( const char* name ) const;

    /** Opens a child compound */
    bool OpenChild( UInt32 index, CAbcCompound& out, CORE::CString& error ) const;

    bool OpenChild( const char* name, CAbcCompound& out, CORE::CString& error ) const;

    /** The time sampling of the property */
    const CAbcTimeSampling& GetTimeSampling( UInt32 index ) const;

    /**
     *  The values of a sample of a scalar or array property as numbers: the extent values of a scalar, all numbers of
     *  an array. False for a property of text or a compound, for a sample that does not exist or for data that does not fit.
     */
    bool ReadNumbers( UInt32 index, UInt64 sample, GUCEF::vector< Float64 >& values ) const;

    bool ReadNumbers( const char* name, UInt64 sample, GUCEF::vector< Float64 >& values ) const;

    /** The texts of a sample of a property of strings */
    bool ReadStrings( UInt32 index, UInt64 sample, CORE::CString::StringVector& values ) const;

    private:

    CAbcCompound( const CAbcCompound& src );
    CAbcCompound& operator=( const CAbcCompound& src );

    /** The bytes of a sample without the 16 byte key in front */
    bool ReadSampleBytes( UInt32 index, UInt64 sample, GUCEF::vector< UInt8 >& bytes ) const;

    const CAbcArchive* m_archive;
    GUCEF::vector< UInt64 > m_children;
    GUCEF::vector< CAbcPropertyHeader > m_headers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */
