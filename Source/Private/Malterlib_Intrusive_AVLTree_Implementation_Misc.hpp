// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NIntrusive
{
	/***************************************************************************************************\
	|¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯|
	| Aggregate private																					|
	|___________________________________________________________________________________________________|
	\***************************************************************************************************/

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	return_not_aliased inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fsp_LinkFromMember(CNode *_pMember)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CLink *
	{
		return &((_pMember->*t_pLinkMember).m_Link);
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	return_not_aliased inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fsp_LinkFromMemberConst(CNode const *_pMember)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CLink *
	{
		return &((_pMember->*t_pLinkMember).m_Link);
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	return_not_aliased inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fsp_MemberFromLink(CLink *_pLink)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
#if defined(DCompiler_MSVC)
		CNode const *pNode = DMibRelaxConstexpr((CNode const *)(void *)(TCLimitsInt<smint>::mc_Max / 2 + 1));
		smint Offset = DMibRelaxConstexpr((uint8 const *)&(pNode->*t_pLinkMember).m_Link - (uint8 const *)pNode);
		return ((CNode *)(((uint8 *)_pLink) - Offset));
#else
		// Not static: clang 23 initializes a static pointer read from a PCH at runtime, which crashes when the linker keeps the read-only copy of another translation unit (MAL-281)
		constexpr CNode const *c_pNode = DMibRelaxConstexpr((CNode const *)(void *)(TCLimitsInt<smint>::mc_Max / 2 + 1));
		static constexpr smint c_Offset = DMibRelaxConstexpr((uint8 const *)&(c_pNode->*t_pLinkMember).m_Link - (uint8 const *)c_pNode);
		return ((CNode *)(((uint8 *)_pLink) - c_Offset));
#endif
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	return_not_aliased inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fsp_MemberFromLinkConst(CLink const *_pLink)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
#if defined(DCompiler_MSVC)
		CNode const *pNode = DMibRelaxConstexpr((CNode const *)(void *)(TCLimitsInt<smint>::mc_Max / 2 + 1));
		smint Offset = DMibRelaxConstexpr((uint8 const *)&(pNode->*t_pLinkMember).m_Link - (uint8 const *)pNode);
		return ((CNode *)(((uint8 *)_pLink) - Offset));
#else
		// Not static: clang 23 initializes a static pointer read from a PCH at runtime, which crashes when the linker keeps the read-only copy of another translation unit (MAL-281)
		constexpr CNode const *c_pNode = DMibRelaxConstexpr((CNode const *)(void *)(TCLimitsInt<smint>::mc_Max / 2 + 1));
		static constexpr smint c_Offset = DMibRelaxConstexpr((uint8 const *)&(c_pNode->*t_pLinkMember).m_Link - (uint8 const *)c_pNode);
		return ((CNode *)(((uint8 *)_pLink) - c_Offset));
#endif
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	void TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fsp_Remove(void *_pTree, CLink &_Link)
	{
		TCAVLTreeAggregate *pTree = static_cast<TCAVLTreeAggregate *>(_pTree);
		pTree->f_Remove(fsp_MemberFromLink(&_Link));
	}

	/***************************************************************************************************\
	|¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯|
	| Aggregate public																					|
	|___________________________________________________________________________________________________|
	\***************************************************************************************************/

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fs_MemberFromLink(CLink *_pLink)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
		return fsp_MemberFromLink(_pLink);
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	constexpr inline_small bool TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::f_IsEmpty() const
	{
		return !(CLink::fs_GetPtr(m_pRoot));
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_small bool TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::f_HasOneElement() const
	{
		CLink *pObject = CLink::fs_GetPtr(m_pRoot);
		if (pObject)
		{
			if (!pObject->f_GetLeftP() && !pObject->f_GetRightP())
				return true;
		}
		return false;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::f_GetRoot() const
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
		if (CLink::fs_GetPtr(m_pRoot))
			return fsp_MemberFromLink(CLink::fs_GetPtr(m_pRoot));
		else
			return nullptr;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fs_GetRight(CNode *_pObject)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
		CLink *pObject = fsp_LinkFromMember(_pObject);

		if (pObject->f_GetRightP())
			return fsp_MemberFromLink(pObject->f_GetRightP());
		else
			return nullptr;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_small auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::fs_GetLeft(CNode *_pObject)
		-> typename TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::CNode *
	{
		CLink *pObject = fsp_LinkFromMember(_pObject);

		if (pObject->f_GetLeftP())
			return fsp_MemberFromLink(pObject->f_GetLeftP());
		else
			return nullptr;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	inline_medium umint TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::f_GetLen() const
	{
		TCIterator<> iNode(this);
		umint Len = 0;
		while (iNode)
		{
			++Len;
			++iNode;
		}
		return Len;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	umint TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::f_GetDepth() const
	{
		auto pRoot = CLink::fs_GetPtr(m_pRoot);
		if (!pRoot)
			return 0;

		return fp_GetDepthRecursive(pRoot);
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::operator == (TCAVLTreeAggregate const &_Other) const
		noexcept(noexcept(fg_GetType<CNode const &>() == fg_GetType<CNode const &>()))
		-> bool
	{
		TCIterator<> iThis = *this;
		TCIterator<> iOther = _Other;

		while (iThis && iOther)
		{
			if (!(*iThis == *iOther))
				return false;
			++iThis;
			++iOther;
		}

		if (!!iThis != !!iOther)
			return false;

		return true;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	auto TCAVLTreeAggregate<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::operator <=> (TCAVLTreeAggregate const &_Other) const
		noexcept(noexcept(fg_GetType<CNode const &>() <=> fg_GetType<CNode const &>()))
	{
		TCIterator<> iThis = *this;
		TCIterator<> iOther = _Other;

		using COrdering = decltype(*iThis <=> *iOther);

		while (iThis && iOther)
		{
			if (auto Result = *iThis <=> *iOther; Result != 0)
				return Result;

			++iThis;
			++iOther;
		}

		if (iThis && !iOther)
			return COrdering::greater;
		if (!iThis && iOther)
			return COrdering::less;

		return COrdering::equivalent;
	}

	/***************************************************************************************************\
	|¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯|
	| Public																							|
	|___________________________________________________________________________________________________|
	\***************************************************************************************************/

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	auto TCAVLTree<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::operator == (TCAVLTree const &_Other) const
		noexcept(noexcept(fg_GetType<typename CSuper::CNode const &>() == fg_GetType<typename CSuper::CNode const &>()))
		-> bool
	{
		return (CSuper const &)(*this) == (CSuper const &)_Other;
	}

	template <auto t_pLinkMember, typename t_CCompare, typename t_CAllocator, typename t_COverrideNodeType>
	auto TCAVLTree<t_pLinkMember, t_CCompare, t_CAllocator, t_COverrideNodeType>::operator <=> (TCAVLTree const &_Other) const
		noexcept(noexcept(fg_GetType<typename CSuper::CNode const &>() <=> fg_GetType<typename CSuper::CNode const &>()))
	{
		return (CSuper const &)(*this) <=> (CSuper const &)_Other;
	}
}
