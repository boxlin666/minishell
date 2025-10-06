/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 13:54:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 18:32:36 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void    ft_lstclear(t_list **lst, void (*del)(void *))
{
    t_list  *current_node;

    if (!lst || !*lst)
        return ;
    while (*lst)
    {
        current_node = (*lst)->next;
        ft_lstdelone(*lst, del);
        *lst = current_node;
    }
    *lst = NULL;
}
