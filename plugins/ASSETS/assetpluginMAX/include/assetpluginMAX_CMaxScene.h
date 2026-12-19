/*
 *  assetpluginMAX: the objects of the Scene stream of a 3ds Max file with their classes and references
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H
#include "assetpluginMAX_CMaxChunkTree.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H
#include "assetpluginMAX_CMaxClass.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The scene of a 3ds Max file: the classes of the ClassDirectory3 stream and the objects of the Scene stream. The Scene
 *  stream is one chunk (0x2029) whose children are the objects; the identifier of such a chunk is the index of its class in
 *  the class directory and the position of the chunk is the index of the object. The references of an object (the other
 *  objects it uses: the transform controller, the object and the material of a node, the sub materials of a multi material,
 *  ...) are numbered by slot; a slot without an object holds -1.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxScene
{
    public:

    typedef GUCEF::vector< CMaxClass > TClassVector;
    typedef GUCEF::vector< Int32 > TReferenceVector;

    CMaxScene( void );

    /** Copies the two streams and reads them; false with the reason in 'error' when a stream does not parse or the scene chunk is missing */
    bool Load( const CORE::CDynamicBuffer& classDirectory, const CORE::CDynamicBuffer& scene, CORE::CString& error );

    UInt32 GetObjectCount( void ) const;

    /** The class of the object; GUCEF_NULL for an index outside the scene or a class index outside the directory */
    const CMaxClass* GetObjectClass( UInt32 objectIndex ) const;

    /** Whether the object is a derived object: chunk 0x2032, which has no class in the class directory; its references are the modifiers and the base object */
    bool IsDerivedObject( UInt32 objectIndex ) const;

    /** The index of the chunk of the object in the tree of the scene; -1 for an index outside the scene */
    Int32 GetObjectChunk( UInt32 objectIndex ) const;

    /** The first child of the chunk of the object with the identifier; -1 when there is none */
    Int32 FindObjectChunk( UInt32 objectIndex, UInt16 chunkId ) const;

    /** The slots of the references of the object (chunk 0x2034 or 0x2035); an empty list for an object without references */
    void GetReferences( UInt32 objectIndex, TReferenceVector& references ) const;

    /** The object in the slot; -1 when the slot is empty or outside the references */
    Int32 GetReference( UInt32 objectIndex, UInt32 slot ) const;

    /** Whether the object exists and its class is of the super class and has the first class identifier */
    bool IsObjectOfFamily( Int32 objectIndex, UInt32 superClass, UInt32 classIdA ) const;

    const CMaxChunkTree& GetTree( void ) const;

    UInt32 GetClassCount( void ) const;

    private:

    CMaxScene( const CMaxScene& src );              /**< not implemented */
    CMaxScene& operator=( const CMaxScene& src );   /**< not implemented */

    bool LoadClasses( CORE::CString& error );

    private:

    CORE::CDynamicBuffer m_classStream;
    CORE::CDynamicBuffer m_sceneStream;
    CMaxChunkTree m_classTree;
    CMaxChunkTree m_sceneTree;
    TClassVector m_classes;
    Int32 m_objectList;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H ? */
