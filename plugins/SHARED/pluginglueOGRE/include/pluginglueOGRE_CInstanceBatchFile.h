/*
 *  pluginglueOGRE: The instance batches of a scene: many copies of one mesh as flat transform lists, the data of a ".gupinst" file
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The instance batches of a scene: for every batch one mesh and a flat list of transforms. Stored as ".gupinst", a binary
 *  file with little endian numbers:
 *
 *    char[ 4 ] "GUPI"; UInt32 version (1); UInt32 batchCount
 *    per batch: string name, mesh, source; UInt32 materialCount and that many strings;
 *               Float32 visibleFrom, visibleTo, windDisableDistance; UInt8 castShadows;
 *               Int32 foliageType (an index into the types of the ".gupfoliage" of the same stem, -1 none);
 *               Float64 origin[ 3 ]; Float32 boundsMin[ 3 ], boundsMax[ 3 ];
 *               UInt32 count; count times { Float32 position[ 3 ], rotation[ 4 ] (x y z w), scale[ 3 ] }
 *    string: UInt32 number of bytes, then the bytes (UTF-8)
 *
 *  The positions are relative to the origin of the batch (metres), so that a batch far from the origin of the scene
 *  keeps the precision of Float32. The bounds are those of the positions relative to the origin. A file is read in
 *  one go and not trusted: every count is checked against the bytes that are left.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstanceBatchFile
{
    public:

    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;         /**< "gupinst" */
    static const UInt32 FloatsPerInstance = 10;     /**< position xyz, rotation xyzw, scale xyz */

    typedef GUCEF::vector< Float32 > TFloatVector;

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SBatch
    {
        CORE::CString name;
        CORE::CString mesh;                         /**< resource name of the cooked scene whose meshes every instance shows */
        CORE::CString source;                       /**< VFS path of the source asset of the mesh */
        CORE::CString::StringVector materials;      /**< resource names of the materials that replace those of the mesh, per slot; an empty entry keeps the own */
        Float32 visibleFrom;                        /**< metres from the camera; 0: from the start */
        Float32 visibleTo;                          /**< metres from the camera beyond which the instances are not drawn; 0: no limit */
        Float32 windDisableDistance;                /**< metres; 0: never */
        bool castShadows;
        Int32 foliageType;
        Float64 origin[ 3 ];
        Float32 boundsMin[ 3 ];
        Float32 boundsMax[ 3 ];
        TFloatVector transforms;                    /**< FloatsPerInstance per instance, the positions relative to the origin */

        SBatch( void );

        UInt32 GetInstanceCount( void ) const;

        void AddInstance( const Float32 position[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ] );
    };
    typedef GUCEF::vector< SBatch > TBatchVector;

    TBatchVector batches;

    CInstanceBatchFile( void );

    /**
     *  Makes the origin of the batch the centre of the bounds of its instance positions, rounded to whole metres, moves the
     *  positions to be relative to it and sets the bounds. The positions count as relative to the origin the batch has now, so
     *  that the call can be repeated; a batch without instances gets the origin 0 and empty bounds.
     */
    static void ComputeOriginAndBounds( SBatch& batch );

    /** Writes the file; false when a part could not be written */
    bool Save( CORE::CIOAccess& out ) const;

    /**
     *  Reads a file written by Save() and replaces the batches. False with a text in 'problem' for a stream that is no
     *  ".gupinst" file, has a version this build does not know, ends early or holds counts that do not fit in it.
     */
    bool Load( CORE::CIOAccess& in, CORE::CString& problem );

    /** Writes the file at a VFS path, replacing what is there */
    bool SaveFile( const CORE::CString& vfsPath, CORE::CString& problem ) const;

    /** Reads the file at a VFS path */
    bool LoadFile( const CORE::CString& vfsPath, CORE::CString& problem );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */
