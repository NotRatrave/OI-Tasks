# Keep the folder selected in VS Code even if ~/.bashrc changes directories.
oi_start_dir=$PWD
if [[ -f ~/.bashrc ]]; then
    source ~/.bashrc
fi
builtin cd -- "$oi_start_dir"
unset oi_start_dir
