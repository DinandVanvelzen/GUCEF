/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CTFREELIST_H
#include "gucefCORE_CTFreeList.h"
#define GUCEF_CORE_CTFREELIST_H
#endif /* GUCEF_CORE_CTFREELIST_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the pooled objects of one player share: the scene manager, the hidden node parked objects hang below, the node
 *  active effect nodes hang below and a name counter. Abandon() nulls the scene manager: from then on pooled objects
 *  forget their Ogre objects without touching Ogre (the scene manager is gone or cleared). Internal to the player.
 */
class CEffectSceneContext
{
    public:

    CEffectSceneContext( void );

    /** Makes the pool node below the root node; false when the scene manager is NULL */
    bool Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* worldParent );

    /** Destroys the pool node (when the scene manager is alive) and forgets the scene manager */
    void Shutdown( void );

    /** Forgets everything without touching Ogre */
    void Abandon( void );

    bool IsAlive( void ) const;

    Ogre::SceneManager* GetSceneManager( void ) const;
    Ogre::SceneNode* GetPoolNode( void ) const;     /**< hidden; parked objects' nodes hang below it */
    Ogre::SceneNode* GetWorldParent( void ) const;  /**< active effect nodes hang below it */

    /** A unique Ogre name, "<prefix>/<counter>" with the player's unique prefix */
    CORE::CString MakeName( const char* kind );

    UInt32 GetObjectsCreated( void ) const;
    void CountObjectCreated( void );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_poolNode;
    Ogre::SceneNode* m_worldParent;
    UInt32 m_nameCounter;
    UInt32 m_objectsCreated;
    CORE::CString m_prefix;
};

typedef CORE::CTSharedPtr< CEffectSceneContext, MT::CNoLock > TEffectSceneContextPtr;

/** The kinds of Ogre objects the pools hold */
enum EEffectPooledKind
{
    EFFECTPOOLEDKIND_PARTICLESYSTEM = 0 ,   /**< resource: the particle template */
    EFFECTPOOLEDKIND_BILLBOARDSET       ,   /**< resource: the material (decals, fill quads) */
    EFFECTPOOLEDKIND_BILLBOARDCHAIN     ,   /**< resource: the material (beams) */
    EFFECTPOOLEDKIND_RIBBONTRAIL        ,   /**< resource: the material (trails) */
    EFFECTPOOLEDKIND_ENTITY             ,   /**< resource: the mesh (shells) */
    EFFECTPOOLEDKIND_LIGHT              ,   /**< resource: empty */

    EFFECTPOOLEDKIND_COUNT
};
typedef enum EEffectPooledKind TEffectPooledKind;

/**
 *  One pooled Ogre object with a scene node of its own, to which it stays attached for its whole life (attaching and
 *  detaching particle systems makes and destroys controllers, and a detached system does not update).
 *
 *  Kept in a CORE::CTFreeList, which default-constructs it: the Ogre object is made on first GetObject() from the kind
 *  and resource given to Init(). Clear() is what the free list calls when the last reference goes: it parks the object
 *  (reset per kind: emitters off and particles cleared, chains and trails cleared, billboards removed, light off),
 *  hides it and moves its node below the pool node. The destructor destroys object and node through the scene manager,
 *  unless the context was abandoned.
 */
class CEffectPooledObject
{
    public:

    CEffectPooledObject( void );
    ~CEffectPooledObject();

    /** Sets what GetObject() makes; called by the pools before the first use */
    void Init( const TEffectSceneContextPtr& context, TEffectPooledKind kind, const CORE::CString& resource );

    bool IsInitialized( void ) const;

    /** The Ogre object, made on first use; NULL when the context is not alive or Ogre refused (logged) */
    Ogre::MovableObject* GetObject( void );

    /** The object's own scene node; NULL before GetObject() succeeded */
    Ogre::SceneNode* GetNode( void ) const;

    /** Moves the node below the world parent and shows it; done by the pools on acquire */
    void Activate( void );

    /** Parks the object (see the class description); called by CTFreeList when it returns to the pool */
    void Clear( void );

    TEffectPooledKind GetKind( void ) const;

    private:

    CEffectPooledObject( const CEffectPooledObject& src );              /**< not implemented */
    CEffectPooledObject& operator=( const CEffectPooledObject& src );   /**< not implemented */

    void Destroy( void );

    TEffectSceneContextPtr m_context;
    TEffectPooledKind m_kind;
    CORE::CString m_resource;
    Ogre::MovableObject* m_object;
    Ogre::SceneNode* m_node;
};

typedef CORE::CTFreeList< CEffectPooledObject, MT::CNoLock > TEffectObjectFreeList;
typedef TEffectObjectFreeList::TSharedPtr TEffectPooledObjectPtr;

/**
 *  The pools of one player: a free list per (kind, resource). Acquire() hands out an activated object; dropping the
 *  last reference parks it. Clear() (at shutdown, with every reference dropped first) destroys every object.
 */
class CEffectObjectPools
{
    public:

    CEffectObjectPools( void );
    ~CEffectObjectPools();

    void SetContext( const TEffectSceneContextPtr& context );

    /** An activated pooled object; a NULL pointer when Ogre could not make it */
    TEffectPooledObjectPtr Acquire( TEffectPooledKind kind, const CORE::CString& resource );

    /** Makes 'count' parked objects of a kind and resource ahead of use */
    bool Prewarm( TEffectPooledKind kind, const CORE::CString& resource, UInt32 count );

    /** Parked objects over all pools */
    UInt32 GetPooledCount( void ) const;

    /** Destroys every pool and its objects; every reference must have been dropped */
    void Clear( void );

    private:

    CEffectObjectPools( const CEffectObjectPools& src );              /**< not implemented */
    CEffectObjectPools& operator=( const CEffectObjectPools& src );   /**< not implemented */

    TEffectObjectFreeList* GetList( TEffectPooledKind kind, const CORE::CString& resource );

    typedef std::pair< Int32, CORE::CString > TPoolKey;
    typedef GUCEF::map< TPoolKey, TEffectObjectFreeList* > TPoolMap;

    TEffectSceneContextPtr m_context;
    TPoolMap m_pools;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H ? */
