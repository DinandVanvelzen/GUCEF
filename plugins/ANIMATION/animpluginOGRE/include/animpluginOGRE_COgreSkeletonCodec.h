/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#include "gucefANIMATION_CIAnimationCodec.h"
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H
#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#include "animpluginOGRE_ogreV1.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREV1_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Codec for Ogre .skeleton files: reads skeleton definitions. The type name is "ogre-skeleton" in the plugin of Ogre
 *  1.x and "ogrenext-skeleton" in the plugin of Ogre-Next, so that both plugins can be loaded in one process, each
 *  with a codec of its own in the codec registry of gucefANIMATION.
 *
 *  The stream (from the VFS or any other IO access) is wrapped as an Ogre::DataStream and imported with the skeleton
 *  serializer of the Ogre 1.x skeleton format (OgreV1Names::TOgreV1SkeletonSerializer) into a skeleton made for the
 *  purpose in Ogre's internal resource group, which is removed again; COgreSkeletonImporter makes the definition.
 *  Needs an Ogre::Root (for the skeleton manager), not a render system. The animations of the file are imported as
 *  clips with COgreClipImporter from a loaded skeleton.
 */
class GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP COgreSkeletonCodec : public ANIMATION::CIAnimationCodec
{
    public:

    /** GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME of the line: "ogre-skeleton" or "ogrenext-skeleton" */
    static const char* const TypeName;

    /** "skeleton" */
    static const char* const FileExtension;

    COgreSkeletonCodec( void );

    virtual ~COgreSkeletonCodec() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Skeletons only */
    virtual bool CanHandle( ANIMATION::TAnimationDefinitionKind kind ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The header chunk of an Ogre skeleton in either byte order followed by "[Serializer_v1." */
    virtual bool CanRead( const void* header, UInt32 headerSize ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when there is no Ogre::Root, the data is not a skeleton Ogre can read or it has no bones */
    virtual bool ReadSkeleton( CORE::CIOAccess& in, ANIMATION::CSkeletonDefinition& skeleton ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */
