/*
 *  assetpluginABC: CAbcArchive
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H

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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H
#include "assetpluginABC_CAbcObject.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#include "assetpluginABC_CAbcTimeSampling.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#include "assetpluginABC_CAbcMetaData.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#include "assetpluginABC_CAbcCompound.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */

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

/**
 *  An Alembic archive written by the Ogawa core, opened through the VFS: the time samplings, the object hierarchy with the
 *  meta data of every object, and access to the properties of each object. The properties are read on demand.
 *
 *  Only the Ogawa container is read: an archive of Alembic before 1.5 is an HDF5 file and is refused with that reason.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcArchive
{
    public:

    CAbcArchive( void );

    ~CAbcArchive();

    /** Opens an archive; false with 'error' for a file that is no archive, is damaged or is of a layout that is not read */
    bool Open( const CORE::CString& path, CORE::CString& error );

    const COgawaFile& GetFile( void ) const;

    /** The version of the Alembic library that wrote the archive, 10709 for 1.7.9 */
    UInt32 GetLibraryVersion( void ) const;

    const CAbcMetaData& GetMetaData( void ) const;

    const GUCEF::vector< CAbcMetaData >& GetIndexedMetaData( void ) const;

    UInt32 GetTimeSamplingCount( void ) const;

    const CAbcTimeSampling& GetTimeSampling( UInt32 index ) const;

    /** The objects, parents before children; the first is the top object of the archive */
    UInt32 GetObjectCount( void ) const;

    const CAbcObject& GetObject( UInt32 index ) const;

    /** Opens the properties of an object */
    bool OpenProperties( UInt32 object, CAbcCompound& out, CORE::CString& error ) const;

    private:

    CAbcArchive( const CAbcArchive& src );
    CAbcArchive& operator=( const CAbcArchive& src );

    bool ReadObjects( UInt64 topGroup, CORE::CString& error );

    COgawaFile m_file;
    UInt32 m_libraryVersion;
    CAbcMetaData m_metaData;
    GUCEF::vector< CAbcMetaData > m_indexedMetaData;
    GUCEF::vector< CAbcTimeSampling > m_timeSamplings;
    GUCEF::vector< CAbcObject > m_objects;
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

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */
