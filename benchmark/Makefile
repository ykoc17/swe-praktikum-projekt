SUBDIRS = unimodal real_world_problems high_dim convex_concave adaptive_smoothing

all: $(SUBDIRS)

$(SUBDIRS):
	$(MAKE) -C $@

clean:
	for dir in $(SUBDIRS); do \
    	$(MAKE) -C $$dir clean; \
	done
	
.PHONY: all clean $(SUBDIRS)