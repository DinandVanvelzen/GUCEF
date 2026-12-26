/*
 *  assetpluginUNREAL: The actors, components and streaming levels of a level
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H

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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The data of one level as the level reader (CUnrealLevelReader) fills it: the actors with their components and properties, the
 *  streaming levels and level instances, the external actor packages and the world settings. Indices in components and actors
 *  refer to the vectors of this object. The package slot of an actor is 0 for the level package and n for external package n
 *  (n-1 in externalPackages).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLevel
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SComponent
    {
        public:

        CORE::CString name;
        CORE::CString className;
        Int32 exportIndex;              /**< export of its package, -1 when unknown */
        Int32 packageSlot;
        Int32 parent;                   /**< index in the components of the level, -1 for none */
        CORE::CString attachSocket;
        CORE::CDataNode properties;
        CORE::CDataNode archetype;      /**< the tagged properties of the archetype chain (nearest archetype first) that 'properties' does not hold; 'properties' wins */

        SComponent( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SActor
    {
        public:

        CORE::CString name;
        CORE::CString label;
        CORE::CString className;
        CORE::CString classPath;        /**< object path of a Blueprint class, empty for a native class */
        Int32 exportIndex;
        Int32 packageSlot;
        Int32 rootComponent;            /**< index in the components of the level, -1 for none */
        Int32 attachParentActor;        /**< index in the actors of the level, -1 for none */
        GUCEF::vector< UInt32 > components;
        CORE::CDataNode properties;
        CORE::CDataNode archetype;      /**< the tagged properties of the archetype chain that 'properties' does not hold; 'properties' wins */
        bool editorOnly;

        SActor( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SStreamingLevel
    {
        public:

        CORE::CString worldPath;
        CORE::CString className;
        Float64 translation[ 3 ];
        Float64 rotation[ 4 ];          /**< quaternion x, y, z, w */
        Float64 scale[ 3 ];

        SStreamingLevel( void );
    };

    typedef GUCEF::vector< SActor >             TActorVector;
    typedef GUCEF::vector< SComponent >         TComponentVector;
    typedef GUCEF::vector< SStreamingLevel >    TStreamingLevelVector;

    CORE::CString name;
    CORE::CString packageName;
    bool usesExternalActors;
    bool partitioned;
    TActorVector actors;
    TComponentVector components;
    TStreamingLevelVector streamingLevels;
    CORE::CString::StringVector externalPackages;   /**< VFS paths, sorted */
    CORE::CDataNode worldSettings;

    CUnrealLevel( void );

    /** Back to the state of a new object */
    void Clear( void );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H ? */
