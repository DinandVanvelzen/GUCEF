/*
 *  gucefVECTORGFX: finds the elements in a part of a scene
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

#ifndef GUCEF_VECTORGFX_CSCENEINDEX_H
#define GUCEF_VECTORGFX_CSCENEINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#include "gucefGEOMETRY_CTDynamicAabbTree.h"
#define GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#endif /* GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneRect;

/*-------------------------------------------------------------------------*/

/** Finds the elements in a part of a scene by their rectangles, over CTDynamicAabbTree with flat boxes. */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneIndex
{
    public:

    CSceneIndex( void );

    ~CSceneIndex();

    /** Adds the element or moves it */
    void Update( UInt64 id, const CSceneRect& rect );

    void Remove( UInt64 id );

    void Clear( void );

    /** In the order of the ids */
    void Query( const CSceneRect& rect, GUCEF::vector< UInt64 >& ids ) const;

    UInt32 GetCount( void ) const;

    private:

    CSceneIndex( const CSceneIndex& src );              /**< not implemented */
    CSceneIndex& operator=( const CSceneIndex& src );   /**< not implemented */

    typedef GEOMETRY::CTDynamicAabbTree< Float64, UInt32 > TTree;
    typedef GUCEF::map< UInt64, UInt32 > TSlotMap;

    TTree m_tree;                              /**< the user data of a box is the slot of the element */
    TSlotMap m_slotOfId;
    GUCEF::vector< UInt64 > m_ids;             /**< by slot, 0 for a free one */
    GUCEF::vector< Int32 > m_boxes;            /**< by slot: the id of the box in the tree */
    GUCEF::vector< Float64 > m_rects;          /**< by slot: x, y, width and height */
    GUCEF::vector< UInt32 > m_freeSlots;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEINDEX_H ? */
