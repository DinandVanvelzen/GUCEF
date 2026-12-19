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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreBillboardSet.h"
#include "OgreBillboard.h"
#include "OgreCamera.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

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
 *  A status icon: it hands its icon to the CEffectIconManager every step, which lays out the icons of a target as a row
 *  and owns the billboards. The layer owns no Ogre object.
 */
class CEffectIconLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectIconLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_fade()
        , m_registered( false )
    {GUCEF_TRACE;
    }

    virtual ~CEffectIconLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& /*services*/, const SEffectLayerFrame& /*frame*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        return true;
    }

    virtual void Update( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Float32 size = m_layer.GetSizeAt( frame.layerNormalizedTime );
        if ( m_layer.scaleWithTarget )
            size *= frame.targetRadius;
        // beyond the cull distance the icon is not drawn; the LOD distance leaves icons on
        const Float32 alpha = frame.culled ? 0.0f : m_layer.GetAlphaAt( frame.layerNormalizedTime ) * m_fade.Step( frame );
        services.icons->SetIcon( this, frame.target, m_layer, frame.position, frame.priority, frame.stacks, size, alpha );
        m_registered = true;
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& services ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( m_registered )
            services.icons->RemoveIcon( this );
        m_registered = false;
    }

    private:

    SEffectLayerFade m_fade;
    bool m_registered;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateIconLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectIconLayer( layer );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectIconManager                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Layout and atlas conventions:
 *
 *  - The icons of a row (the icons of one target; an icon without a target forms a row of its own) are ordered by the
 *    effect priority, the highest first, the oldest first on a tie. The row is centred on the attach point of its first
 *    icon and runs along the right vector of the first camera of the scene manager (the world X axis without a camera).
 *  - Every icon is a square of its size with a gap of a tenth of it after it.
 *  - The atlas is iconColumns x iconRows cells, row major, cell 0 at the top left; iconCell is the cell of the icon.
 *  - Stacks: with iconShowStacks and more than one stack, the decimal digits of min(stacks, 99) follow the icon, each a
 *    square of half the icon's size. The digit d is the cell iconDigitCell + d of the same atlas (the digit 0 first).
 *  - The colour of a billboard is the layer colour, its alpha multiplied by the alpha the layer passes.
 */
struct CEffectIconManager::SImpl
{
    struct SEntry
    {
        const void* owner;
        const SEffectTargetState* target;
        CORE::CString material;
        UInt32 cell, columns, rows, digitCell;
        bool showStacks;
        Ogre::ColourValue colour;
        Ogre::Vector3 anchor;
        Int32 priority;
        UInt32 stacks;
        Float32 size;
        Float32 alpha;
        UInt32 sequence;
    };

    struct SRow
    {
        GUCEF::vector< OgreV1::Billboard* > boards;
        GUCEF::vector< OgreV1::BillboardSet* > sets;      /**< the set of each billboard */
        bool dirty;

        SRow( void ) : boards(), sets(), dirty( true ) {}
    };

    struct SSetRecord
    {
        TEffectPooledObjectPtr object;
        OgreV1::BillboardSet* set;

        Float32 largest;                /**< the largest billboard the set had */

        SSetRecord( void ) : object(), set( GUCEF_NULL ), largest( 0.0f ) {}
    };

    typedef GUCEF::vector< SEntry > TEntryVector;
    typedef GUCEF::map< const void*, SRow > TRowMap;
    typedef GUCEF::map< CORE::CString, SSetRecord > TSetMap;

    TEffectSceneContextPtr context;
    CEffectObjectPools pools;
    TEntryVector entries;
    TRowMap rows;
    TSetMap sets;
    UInt32 sequence;
    Ogre::Vector3 right;
    const Ogre::Camera* camera;
    GUCEF::vector< const SEntry* > members;     /**< the entries of the row that is built, kept for its memory */
    GUCEF::vector< UInt32 > digitCounts;        /**< the digits of the stack count of each of them */

    SImpl( void ) : context(), pools(), entries(), rows(), sets(), sequence( 0 ), right( Ogre::Vector3::UNIT_X ), camera( GUCEF_NULL ), members(), digitCounts() {}

    static const void* RowKey( const SEntry& entry )
    {GUCEF_TRACE;

        return GUCEF_NULL != entry.target ? static_cast< const void* >( entry.target ) : entry.owner;
    }

    SEntry* FindEntry( const void* owner )
    {GUCEF_TRACE;

        for ( size_t i=0; i<entries.size(); ++i )
            if ( entries[ i ].owner == owner )
                return &entries[ i ];
        return GUCEF_NULL;
    }

    void MarkRowDirty( const void* key )
    {GUCEF_TRACE;

        rows[ key ].dirty = true;
    }

    Ogre::Vector3 GetCameraRight( void ) const
    {GUCEF_TRACE;

        if ( GUCEF_NULL != camera )
            return camera->getDerivedRight();
        Ogre::SceneManager* sm = context->GetSceneManager();
        if ( GUCEF_NULL != sm )
        {
            const Ogre::Camera* first = CEffectLine::GetFirstCamera( *sm );
            if ( GUCEF_NULL != first )
                return first->getDerivedRight();
        }
        return Ogre::Vector3::UNIT_X;
    }

    OgreV1::BillboardSet* GetSet( const CORE::CString& material )
    {GUCEF_TRACE;

        TSetMap::iterator i = sets.find( material );
        if ( i != sets.end() )
            return (*i).second.set;

        SSetRecord record;
        record.object = pools.Acquire( EFFECTPOOLEDKIND_BILLBOARDSET, material );
        if ( record.object.IsNULL() )
            return GUCEF_NULL;
        record.set = static_cast< OgreV1::BillboardSet* >( record.object->GetObject() );
        record.set->clear();
        record.set->setBillboardType( OgreV1::BBT_POINT );
        record.set->setBillboardOrigin( OgreV1::BBO_CENTER );
        record.set->setDefaultDimensions( 1.0f, 1.0f );
        record.set->setVisible( true );
        sets[ material ] = record;
        return record.set;
    }

    OgreV1::Billboard* AddBillboard( const SEntry& entry, UInt32 cell, const Ogre::Vector3& position, Float32 size, SRow& row )
    {GUCEF_TRACE;

        OgreV1::BillboardSet* set = GetSet( entry.material );
        if ( GUCEF_NULL == set )
            return GUCEF_NULL;
        OgreV1::Billboard* board = set->createBillboard( position, entry.colour );
        if ( GUCEF_NULL == board )
            return GUCEF_NULL;
        board->setDimensions( size, size );
        SSetRecord& record = sets[ entry.material ];
        if ( size > record.largest )
            record.largest = size;
        const UInt32 columns = entry.columns > 0 ? entry.columns : 1;
        const UInt32 rowCount = entry.rows > 0 ? entry.rows : 1;
        const UInt32 index = cell % ( columns * rowCount );
        const Float32 u0 = (Float32) ( index % columns ) / (Float32) columns;
        const Float32 v0 = (Float32) ( index / columns ) / (Float32) rowCount;
        board->setTexcoordRect( u0, v0, u0 + 1.0f / (Float32) columns, v0 + 1.0f / (Float32) rowCount );
        row.boards.push_back( board );
        row.sets.push_back( set );
        return board;
    }

    void ClearRow( SRow& row )
    {GUCEF_TRACE;

        for ( size_t i=0; i<row.boards.size(); ++i )
            row.sets[ i ]->removeBillboard( row.boards[ i ] );
        row.boards.clear();
        row.sets.clear();
    }

    /** Lays the visible icons of one row out; the entries are those of the row key */
    void BuildRow( const void* key, SRow& row )
    {GUCEF_TRACE;

        ClearRow( row );

        members.clear();
        for ( size_t i=0; i<entries.size(); ++i )
            if ( RowKey( entries[ i ] ) == key && entries[ i ].alpha > 0.0f && entries[ i ].size > 0.0f )
                members.push_back( &entries[ i ] );
        // insertion sort: the highest priority first, the oldest first on a tie
        for ( size_t i=1; i<members.size(); ++i )
        {
            const SEntry* moving = members[ i ];
            size_t j = i;
            while ( j > 0 && ( members[ j - 1 ]->priority < moving->priority ||
                               ( members[ j - 1 ]->priority == moving->priority && members[ j - 1 ]->sequence > moving->sequence ) ) )
            {
                members[ j ] = members[ j - 1 ];
                --j;
            }
            members[ j ] = moving;
        }
        if ( members.empty() )
            return;

        // digits of the stack counts, and the width of the row
        Float32 width = 0.0f;
        digitCounts.clear();
        for ( size_t i=0; i<members.size(); ++i )
        {
            const SEntry& entry = *members[ i ];
            UInt32 digits = 0;
            if ( entry.showStacks && entry.stacks > 1 )
                digits = entry.stacks > 9 ? 2 : 1;
            digitCounts.push_back( digits );
            width += entry.size * 1.1f + (Float32) digits * entry.size * 0.5f;
        }
        width -= members.back()->size * 0.1f;

        const Ogre::Vector3 origin = members[ 0 ]->anchor;
        Float32 cursor = -width * 0.5f;
        for ( size_t i=0; i<members.size(); ++i )
        {
            const SEntry& entry = *members[ i ];
            AddBillboard( entry, entry.cell, origin + right * ( cursor + entry.size * 0.5f ), entry.size, row );
            cursor += entry.size * 1.1f;
            if ( digitCounts[ i ] > 0 )
            {
                const UInt32 shown = entry.stacks > 99 ? 99 : entry.stacks;
                const Float32 digitSize = entry.size * 0.5f;
                if ( 2 == digitCounts[ i ] )
                {
                    AddBillboard( entry, entry.digitCell + shown / 10, origin + right * ( cursor + digitSize * 0.5f ), digitSize, row );
                    cursor += digitSize;
                }
                AddBillboard( entry, entry.digitCell + shown % 10, origin + right * ( cursor + digitSize * 0.5f ), digitSize, row );
                cursor += digitSize;
            }
        }
    }

    void ReleaseAll( void )
    {GUCEF_TRACE;

        rows.clear();
        entries.clear();
        sets.clear();
    }
};

/*-------------------------------------------------------------------------*/

CEffectIconManager::CEffectIconManager( void )
    : m_impl( GUCEF_NEW SImpl() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectIconManager::~CEffectIconManager()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::SetContext( const TEffectSceneContextPtr& context )
{GUCEF_TRACE;

    m_impl->context = context;
    m_impl->pools.SetContext( context );
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::SetCamera( const Ogre::Camera* camera )
{GUCEF_TRACE;

    m_impl->camera = camera;
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::SetIcon( const void* owner, const SEffectTargetState* target, const SFX::SEffectLayer& layer,
                             const Ogre::Vector3& anchor, Int32 priority, UInt32 stacks, Float32 size, Float32 alpha )
{GUCEF_TRACE;

    if ( m_impl->context.IsNULL() || !m_impl->context->IsAlive() )
        return;

    SImpl::SEntry* existing = m_impl->FindEntry( owner );
    SImpl::SEntry entry;
    entry.owner = owner;
    entry.target = target;
    entry.material = existing != GUCEF_NULL ? existing->material : ResolveEffectMaterial( layer.material );
    entry.cell = layer.iconCell;
    entry.columns = layer.iconColumns;
    entry.rows = layer.iconRows;
    entry.digitCell = layer.iconDigitCell;
    entry.showStacks = layer.iconShowStacks;
    entry.colour = Ogre::ColourValue( layer.colour.r, layer.colour.g, layer.colour.b, layer.colour.a * ( alpha < 1.0f ? alpha : 1.0f ) );
    entry.anchor = anchor;
    entry.priority = priority;
    entry.stacks = stacks;
    entry.size = size;
    entry.alpha = alpha;

    if ( GUCEF_NULL == existing )
    {
        entry.sequence = ++m_impl->sequence;
        m_impl->entries.push_back( entry );
        m_impl->MarkRowDirty( SImpl::RowKey( entry ) );
        return;
    }

    entry.sequence = existing->sequence;
    const bool changed = existing->target != entry.target || existing->cell != entry.cell || existing->columns != entry.columns ||
                         existing->rows != entry.rows || existing->digitCell != entry.digitCell || existing->showStacks != entry.showStacks ||
                         existing->colour != entry.colour || existing->anchor != entry.anchor || existing->priority != entry.priority ||
                         existing->stacks != entry.stacks || existing->size != entry.size || existing->alpha != entry.alpha;
    if ( changed )
    {
        m_impl->MarkRowDirty( SImpl::RowKey( *existing ) );
        *existing = entry;
        m_impl->MarkRowDirty( SImpl::RowKey( entry ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::RemoveIcon( const void* owner )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_impl->entries.size(); ++i )
    {
        if ( m_impl->entries[ i ].owner == owner )
        {
            m_impl->MarkRowDirty( SImpl::RowKey( m_impl->entries[ i ] ) );
            m_impl->entries.erase( m_impl->entries.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::Apply( void )
{GUCEF_TRACE;

    if ( m_impl->context.IsNULL() || !m_impl->context->IsAlive() )
        return;

    try
    {
        // a camera that turned moves the rows: they are laid out again
        if ( !m_impl->rows.empty() )
        {
            const Ogre::Vector3 right = m_impl->GetCameraRight();
            if ( right.squaredDistance( m_impl->right ) > 1e-8f )
            {
                m_impl->right = right;
                SImpl::TRowMap::iterator r = m_impl->rows.begin();
                while ( r != m_impl->rows.end() )
                {
                    (*r).second.dirty = true;
                    ++r;
                }
            }
        }

        bool changed = false;
        SImpl::TRowMap::iterator r = m_impl->rows.begin();
        while ( r != m_impl->rows.end() )
        {
            SImpl::SRow& row = (*r).second;
            if ( row.dirty )
            {
                m_impl->BuildRow( (*r).first, row );
                row.dirty = false;
                changed = true;
            }
            if ( row.boards.empty() )
            {
                // a row without a visible icon holds nothing: dropped unless an entry still names it
                bool used = false;
                for ( size_t i=0; i<m_impl->entries.size() && !used; ++i )
                    used = SImpl::RowKey( m_impl->entries[ i ] ) == (*r).first;
                if ( !used )
                {
                    m_impl->rows.erase( r++ );
                    continue;
                }
            }
            ++r;
        }

        // a set without a billboard goes back to the pool
        SImpl::TSetMap::iterator s = m_impl->sets.begin();
        while ( s != m_impl->sets.end() )
        {
            if ( 0 == (*s).second.set->getNumBillboards() )
            {
                m_impl->sets.erase( s++ );
                continue;
            }
            if ( changed )
                CEffectLine::UpdateBounds( *(*s).second.set, (*s).second.largest );
            ++s;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectIconManager: The icons cannot be laid out: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::Shutdown( void )
{GUCEF_TRACE;

    // the pooled sets are parked by dropping them, then destroyed with the scene alive
    m_impl->ReleaseAll();
    m_impl->pools.Clear();
    m_impl->pools.SetContext( TEffectSceneContextPtr() );
    m_impl->context = TEffectSceneContextPtr();
}

/*-------------------------------------------------------------------------*/

void
CEffectIconManager::Abandon( void )
{GUCEF_TRACE;

    // the context is abandoned: the pooled sets forget their Ogre objects when they go
    m_impl->ReleaseAll();
    m_impl->pools.Clear();
    m_impl->pools.SetContext( TEffectSceneContextPtr() );
    m_impl->context = TEffectSceneContextPtr();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
