/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:03:32 by helin             #+#    #+#             */
/*   Updated: 2025/10/27 17:32:17 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/**
 * @brief  Extracts a line (up to and including '\n', or to EOF)
 * from the stash.
 * Updates the stash to contain only the remainder.
 *
 * @param  stash_ptr  Pointer to the static stash string.
 * @return char* A new string (the line), or NULL on malloc error or EOF.
 */
static char *extract_line(char **stash_ptr)
{
    char    *line;
    char    *new_stash;
    char    *newline_ptr;
    size_t  line_len;
    size_t  stash_len;

    // 1. Handle EOF case: If stash is NULL or empty, nothing to extract.
    if (!*stash_ptr || **stash_ptr == '\0')
    {
        free(*stash_ptr); // Free the (NULL or "") stash
        *stash_ptr = NULL;
        return (NULL); // Signal EOF or nothing to do
    }

    // 2. Find the newline or the end of the string
    newline_ptr = ft_strchr(*stash_ptr, '\n');
    stash_len = ft_strlen(*stash_ptr);

    // 3. Calculate length of the line to extract
    if (newline_ptr)
        line_len = (newline_ptr - *stash_ptr) + 1; // Include the '\n'
    else
        line_len = stash_len; // No newline found, line is the whole stash

    // 4. Allocate and create the line
    line = ft_substr(*stash_ptr, 0, line_len);
    if (!line)
        return (NULL); // Malloc failure

    // 5. Allocate and create the *new* stash (the remainder)
    //    !! DATA LOSS FIX !!: We use the already calculated stash_len
    new_stash = ft_substr(*stash_ptr, line_len, stash_len - line_len);
    if (!new_stash)
    {
        free(line); // Free the line we just allocated
        return (NULL); // Malloc failure
    }

    // 6. !! DATA LOSS FIX !!
    //    Only free the old stash *after* both allocations succeed
    free(*stash_ptr);
    *stash_ptr = new_stash;

    // 7. !! LOGIC BUG FIX !!
    //    Do not check for empty line. An empty line ("") is a valid line.
    //    The check at the *top* of this function handles true EOF.
    return (line);
}

/**
 * @brief  Reads from fd into the stash until a '\n' is found or EOF.
 *
 * @param  fd         File descriptor to read from.
 * @param  stash_ptr  Pointer to the static stash string.
 * @return int        0 on success, -1 on read error or malloc error.
 */
static int  read_to_stash(int fd, char **stash_ptr)
{
    ssize_t bytes_read;
    char    *buf;
    char    *temp; // Temporary pointer for safe strjoin

    // 1. Allocate read buffer
    buf = malloc(BUFFER_SIZE + 1);
    if (!buf)
        return (-1); // Malloc failure
    bytes_read = 1; // Initialize to enter loop

    // 2. Loop while read is successful
    while (bytes_read > 0)
    {
        bytes_read = read(fd, buf, BUFFER_SIZE);
        if (bytes_read < 0) // Read error
        {
            free(buf);
            return (-1);
        }
        if (bytes_read == 0)
            break; // EOF reached, stop reading

        // Null-terminate the buffer
        buf[bytes_read] = '\0';

        // 3. !! LEAK FIX & CRASH FIX !!
        //    Use a temp pointer to join stash and buffer
        temp = ft_strjoin(*stash_ptr, buf);

        // Free the *old* stash (safe even if *stash_ptr is NULL)
        free(*stash_ptr);

        // Point stash to the new, combined string
        *stash_ptr = temp;

        // Check if ft_strjoin failed (malloc error)
        if (!*stash_ptr)
        {
            free(buf);
            return (-1);
        }

        // 4. Check if we found a newline in the *new* stash
        if (ft_strchr(*stash_ptr, '\n'))
            break; // Found it, stop reading
    }

    // 5. Clean up the buffer
    free(buf);
    return (0); // Success
}

/**
 * @brief  Returns the next line from a file descriptor.
 *
 * @param  fd  File descriptor.
 * @return char* The line (heap-allocated), or NULL if EOF or error.
 */
char    *get_next_line(int fd)
{
    char        *line;
    int         result;
    static char *stash[1024]; // Assuming 1024 is max FDs (e.g., OPEN_MAX)

    // 1. Basic error checking
    if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
        return (NULL);

    // 2. Read from fd, fill stash until \n or EOF
    result = read_to_stash(fd, &stash[fd]);

    // 3. Handle read errors or malloc errors from read_to_stash
    if (result == -1)
    {
        free(stash[fd]); // Free any partial data
        stash[fd] = NULL;
        return (NULL);
    }

    // 4. Extract the line from the stash.
    //    extract_line now correctly handles stash updates and EOF.
    line = extract_line(&stash[fd]);

    // 5. !! LOGIC BUG FIX !!
    //    Removed the "if (line && *line == '\0')" check.
    //    If line is NULL, it means EOF or a malloc error in extract_line.
    //    If it was a malloc error, we must free the stash to be safe.
    if (!line)
    {
        free(stash[fd]); // Free the stash (safe if already NULL)
        stash[fd] = NULL;
    }

    return (line);
}
