/*
 *  assetpluginUNREAL: Reads the foliage instances of an InstancedFoliageActor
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the native data of an InstancedFoliageActor export, the part after its tagged properties: the instance base cache and
 *  the foliage infos, one per foliage type, with the instances of each. Locations are those of the level in centimetres and
 *  rotations are Unreal rotators in degrees. Instances that the editor marked deleted are counted and left out. The layouts of
 *  the engine versions are those of ws9_brief 2.3; the foliage custom version of the package selects the fields.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealFoliageActorReader
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SInstance
    {
        public:

        Float64 location[ 3 ];
        Float64 rotation[ 3 ];      /**< pitch, yaw, roll */
        Float32 scale[ 3 ];
        UInt32 flags;
        bool procedural;            /**< the instance carries a procedural guid */

        SInstance( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SInfo
    {
        public:

        Int32 foliageType;          /**< package index of the foliage type: an export is a type of the level, an import an asset */
        UInt8 implType;             /**< 0 unknown, 1 static mesh, 2 actor, 3 instanced static mesh actor */
        Int32 component;            /**< package index of the foliage instanced static mesh component, 0 for none */
        GUCEF::vector< SInstance > instances;
        UInt32 deleted;             /**< instances left out because they are marked deleted */

        SInfo( void );
    };

    CUnrealFoliageActorReader( void );

    /** False with GetError() set when the layout cannot be read; infos read before the failure are dropped */
    bool Read( CUnrealPackage& package, UInt32 foliageActorExport );

    const GUCEF::vector< SInfo >& GetInfos( void ) const;

    /** The number of entries of the instance base cache */
    UInt32 GetBaseCount( void ) const;

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    /** True when infos after the last one in GetInfos() exist but have a layout that is not read (foliage of actors) */
    bool IsIncomplete( void ) const;

    private:

    CUnrealFoliageActorReader( const CUnrealFoliageActorReader& src );              /**< not implemented */
    CUnrealFoliageActorReader& operator=( const CUnrealFoliageActorReader& src );   /**< not implemented */

    void Clear( void );

    private:

    GUCEF::vector< SInfo > m_infos;
    UInt32 m_baseCount;
    bool m_incomplete;
    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H ? */
